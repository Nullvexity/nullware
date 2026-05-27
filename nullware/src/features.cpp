#include "features.h"
#include <algorithm>
#include <cmath>

// ============================================================
//  Roblox Traversal Helpers
// ============================================================

uintptr_t roblox::GetDataModel(const Memory& mem) {
    uintptr_t base = mem.GetBaseAddress();

    // Method: VisualEngine -> DataModel
    uintptr_t visualEngine = mem.Read<uintptr_t>(base + offsets::VisualEnginePointer);
    if (!visualEngine) return 0;

    uintptr_t dm1 = mem.Read<uintptr_t>(visualEngine + offsets::VisualEngineToDataModel1);
    if (!dm1) return 0;

    uintptr_t dataModel = mem.Read<uintptr_t>(dm1 + offsets::VisualEngineToDataModel2);
    return dataModel;
}

std::string roblox::GetClassName(const Memory& mem, uintptr_t instance) {
    if (!instance) return "";

    uintptr_t classDesc = mem.Read<uintptr_t>(instance + offsets::ClassDescriptor);
    if (!classDesc) return "";

    uintptr_t namePtr = mem.Read<uintptr_t>(classDesc + offsets::ClassDescriptorToClassName);
    if (!namePtr) return "";

    return mem.ReadString(namePtr, 64);
}

std::string roblox::GetName(const Memory& mem, uintptr_t instance) {
    if (!instance) return "";

    uintptr_t namePtr = mem.Read<uintptr_t>(instance + offsets::Name);
    if (!namePtr) return "";

    int nameLen = mem.Read<int>(namePtr + offsets::NameSize);

    // Roblox small string optimization: if length < 16, string is inline
    if (nameLen < 16) {
        return mem.ReadString(namePtr, nameLen);
    }

    uintptr_t strPtr = mem.Read<uintptr_t>(namePtr);
    if (!strPtr) return "";
    return mem.ReadString(strPtr, (std::min)(nameLen, 256));
}

void roblox::ForEachChild(const Memory& mem, uintptr_t instance, void(*fn)(const Memory&, uintptr_t, void*), void* userData) {
    if (!instance) return;

    uintptr_t childrenPtr = mem.Read<uintptr_t>(instance + offsets::Children);
    if (!childrenPtr) return;

    uintptr_t start = mem.Read<uintptr_t>(childrenPtr);
    uintptr_t end   = mem.Read<uintptr_t>(childrenPtr + offsets::ChildrenEnd);
    if (!start || !end || end <= start) return;

    size_t count = (end - start) / sizeof(uintptr_t);
    if (count > 5000) count = 5000; // Safety limit

    for (size_t i = 0; i < count; i++) {
        uintptr_t child = mem.Read<uintptr_t>(start + i * sizeof(uintptr_t));
        if (child) {
            fn(mem, child, userData);
        }
    }
}

uintptr_t roblox::FindFirstChild(const Memory& mem, uintptr_t instance, const std::string& name) {
    struct FindData {
        const Memory* mem;
        std::string target;
        uintptr_t result;
    };

    FindData data{ &mem, name, 0 };

    ForEachChild(mem, instance, [](const Memory& m, uintptr_t child, void* ud) {
        auto* d = static_cast<FindData*>(ud);
        if (d->result) return; // Already found
        std::string n = roblox::GetName(m, child);
        if (n == d->target) {
            d->result = child;
        }
    }, &data);

    return data.result;
}

uintptr_t roblox::GetService(const Memory& mem, uintptr_t dataModel, const std::string& serviceName) {
    struct FindData {
        const Memory* mem;
        std::string target;
        uintptr_t result;
    };

    FindData data{ &mem, serviceName, 0 };

    ForEachChild(mem, dataModel, [](const Memory& m, uintptr_t child, void* ud) {
        auto* d = static_cast<FindData*>(ud);
        if (d->result) return;
        std::string cn = roblox::GetClassName(m, child);
        if (cn == d->target) {
            d->result = child;
        }
    }, &data);

    return data.result;
}

Vec3 roblox::GetPartPosition(const Memory& mem, uintptr_t part) {
    if (!part) return {};

    uintptr_t primitive = mem.Read<uintptr_t>(part + offsets::Primitive);
    if (!primitive) return {};

    Vec3 pos;
    pos.x = mem.Read<float>(primitive + offsets::Position);
    pos.y = mem.Read<float>(primitive + offsets::Position + 4);
    pos.z = mem.Read<float>(primitive + offsets::Position + 8);
    return pos;
}

Matrix4 roblox::GetViewMatrix(const Memory& mem, uintptr_t camera) {
    Matrix4 vm{};
    if (!camera) return vm;
    mem.ReadBytes(camera + offsets::viewmatrix, &vm, sizeof(Matrix4));
    return vm;
}

bool roblox::WorldToScreen(const Vec3& world, const Matrix4& vm, float screenW, float screenH, Vec2& out) {
    float w = vm.m[3][0] * world.x + vm.m[3][1] * world.y + vm.m[3][2] * world.z + vm.m[3][3];
    if (w < 0.001f) return false;

    float x = vm.m[0][0] * world.x + vm.m[0][1] * world.y + vm.m[0][2] * world.z + vm.m[0][3];
    float y = vm.m[1][0] * world.x + vm.m[1][1] * world.y + vm.m[1][2] * world.z + vm.m[1][3];

    float invW = 1.0f / w;
    x *= invW;
    y *= invW;

    out.x = (screenW * 0.5f) + (x * screenW * 0.5f);
    out.y = (screenH * 0.5f) - (y * screenH * 0.5f);

    return (out.x >= 0 && out.x <= screenW && out.y >= 0 && out.y <= screenH);
}

// ============================================================
//  Feature Logic
// ============================================================

bool features::TryAttach(Memory& mem, FeatureSettings& settings) {
    if (mem.IsAttached()) {
        settings.attached = true;
        return true;
    }

    bool result = mem.Attach(L"RobloxPlayerBeta.exe");
    if (!result) {
        // Try UWP version
        result = mem.Attach(L"Windows10Universal.exe");
    }

    settings.attached = result;
    if (result) {
        settings.statusText = "Attached to Roblox (PID: " + std::to_string(mem.GetProcessId()) + ")";
    } else {
        settings.statusText = "Waiting for Roblox...";
    }

    return result;
}

void features::RefreshPointers(Memory& mem, FeatureSettings& settings) {
    if (!settings.attached) return;

    // Resolve DataModel
    settings.dataModel = roblox::GetDataModel(mem);
    if (!settings.dataModel) {
        settings.statusText = "Attached - Waiting for game to load...";
        return;
    }

    // Get Players service
    settings.players = roblox::GetService(mem, settings.dataModel, "Players");

    // Get Workspace
    settings.workspace = roblox::GetService(mem, settings.dataModel, "Workspace");

    // Get Camera
    if (settings.workspace) {
        settings.camera = mem.Read<uintptr_t>(settings.workspace + offsets::Camera);
    }

    // Get LocalPlayer
    if (settings.players) {
        settings.localPlayer = mem.Read<uintptr_t>(settings.players + offsets::LocalPlayer);
    }

    if (settings.localPlayer && settings.camera) {
        settings.statusText = "Attached - In Game";
    } else if (settings.dataModel) {
        settings.statusText = "Attached - In Lobby";
    }
}

void features::RunAimbot(Memory& mem, FeatureSettings& settings) {
    if (!settings.aimbotEnabled || !settings.aimbotKeyHeld) return;
    if (!settings.localPlayer || !settings.camera || !settings.players) return;

    // Get local player's character
    uintptr_t localCharacter = roblox::FindFirstChild(mem, settings.workspace, roblox::GetName(mem, settings.localPlayer));
    if (!localCharacter) return;

    // Get local head position for distance comparison
    uintptr_t localHead = roblox::FindFirstChild(mem, localCharacter, "Head");
    if (!localHead) return;
    Vec3 localPos = roblox::GetPartPosition(mem, localHead);

    // Get camera info for screen projection
    Matrix4 viewMatrix = roblox::GetViewMatrix(mem, settings.camera);

    // Screen center
    float screenW = 1920.0f; // Will be overridden by viewport
    float screenH = 1080.0f;

    // Try to read viewport size from camera
    Vec2 viewport;
    viewport.x = mem.Read<float>(settings.camera + offsets::ViewportSize);
    viewport.y = mem.Read<float>(settings.camera + offsets::ViewportSize + 4);
    if (viewport.x > 100 && viewport.y > 100) {
        screenW = viewport.x;
        screenH = viewport.y;
    }

    Vec2 screenCenter = { screenW * 0.5f, screenH * 0.5f };

    // Find closest enemy to crosshair
    float closestDist = settings.aimbotFov;
    Vec3 closestPos = {};
    bool foundTarget = false;

    struct AimData {
        Memory* mem;
        FeatureSettings* settings;
        Matrix4* viewMatrix;
        float screenW, screenH;
        Vec2 screenCenter;
        Vec3 localPos;
        uintptr_t localCharacter;
        float* closestDist;
        Vec3* closestPos;
        bool* foundTarget;
    };

    AimData aimData{
        &mem, &settings, &viewMatrix,
        screenW, screenH, screenCenter, localPos, localCharacter,
        &closestDist, &closestPos, &foundTarget
    };

    // Iterate over all players
    roblox::ForEachChild(mem, settings.players, [](const Memory& m, uintptr_t playerInstance, void* ud) {
        auto* data = static_cast<AimData*>(ud);

        // Skip local player
        if (playerInstance == data->settings->localPlayer) return;

        // Get player's character name (same as player name)
        std::string playerName = roblox::GetName(m, playerInstance);
        if (playerName.empty()) return;

        // Find their character in workspace
        uintptr_t character = roblox::FindFirstChild(m, data->settings->workspace, playerName);
        if (!character) return;

        // Get target bone
        std::string boneName = "Head";
        if (data->settings->aimbotTargetBone == 1) boneName = "UpperTorso";
        if (data->settings->aimbotTargetBone == 2) boneName = "HumanoidRootPart";

        uintptr_t targetPart = roblox::FindFirstChild(m, character, boneName);
        if (!targetPart) {
            // Fallback for R6
            if (boneName == "UpperTorso") {
                targetPart = roblox::FindFirstChild(m, character, "Torso");
            }
            if (!targetPart) {
                targetPart = roblox::FindFirstChild(m, character, "Head");
            }
        }
        if (!targetPart) return;

        // Check if humanoid has health > 0
        uintptr_t humanoid = roblox::FindFirstChild(m, character, "Humanoid");
        if (humanoid) {
            float health = m.Read<float>(humanoid + offsets::Health);
            if (health <= 0.0f) return;
        }

        Vec3 targetPos = roblox::GetPartPosition(m, targetPart);

        // World to screen
        Vec2 screenPos;
        if (!roblox::WorldToScreen(targetPos, *data->viewMatrix, data->screenW, data->screenH, screenPos))
            return;

        // Distance from crosshair
        float dist = (screenPos - data->screenCenter).Length();
        if (dist < *data->closestDist) {
            *data->closestDist = dist;
            *data->closestPos = targetPos;
            *data->foundTarget = true;
        }
    }, &aimData);

    if (!foundTarget) return;

    // Calculate aim angles and move mouse smoothly
    // Get camera position
    Vec3 camPos;
    camPos.x = mem.Read<float>(settings.camera + offsets::CameraPos);
    camPos.y = mem.Read<float>(settings.camera + offsets::CameraPos + 4);
    camPos.z = mem.Read<float>(settings.camera + offsets::CameraPos + 8);

    // Project target to screen
    Vec2 targetScreen;
    if (!roblox::WorldToScreen(closestPos, viewMatrix, screenW, screenH, targetScreen))
        return;

    // Calculate delta from screen center
    Vec2 delta = targetScreen - screenCenter;

    // Apply smoothing
    float smoothFactor = (std::max)(1.0f, settings.aimbotSmoothness);
    delta.x /= smoothFactor;
    delta.y /= smoothFactor;

    // Move mouse
    if (std::abs(delta.x) > 0.5f || std::abs(delta.y) > 0.5f) {
        INPUT input{};
        input.type = INPUT_MOUSE;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;
        input.mi.dx = static_cast<LONG>(delta.x);
        input.mi.dy = static_cast<LONG>(delta.y);
        SendInput(1, &input, sizeof(INPUT));
    }
}

void features::RunSpeedHack(Memory& mem, FeatureSettings& settings) {
    if (!settings.localPlayer || !settings.workspace) return;

    // Get character
    std::string playerName = roblox::GetName(mem, settings.localPlayer);
    if (playerName.empty()) return;

    uintptr_t character = roblox::FindFirstChild(mem, settings.workspace, playerName);
    if (!character) return;

    uintptr_t humanoid = roblox::FindFirstChild(mem, character, "Humanoid");
    if (!humanoid) return;

    if (settings.speedEnabled) {
        mem.Write<float>(humanoid + offsets::WalkSpeed, settings.speedValue);
    }
}

void features::Update(Memory& mem, FeatureSettings& settings) {
    // Check attachment
    if (!settings.attached || !mem.IsAttached()) {
        settings.attached = false;
        settings.dataModel = 0;
        settings.localPlayer = 0;
        return;
    }

    // Refresh pointers periodically
    RefreshPointers(mem, settings);

    // Check keybind for aimbot
    settings.aimbotKeyHeld = (GetAsyncKeyState(settings.aimbotKeybind) & 0x8000) != 0;

    // Run features
    RunAimbot(mem, settings);
    RunSpeedHack(mem, settings);
}
