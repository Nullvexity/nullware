#pragma once
#include "memory.h"
#include "offsets.h"
#include <cmath>
#include <mutex>

// ============================================================
//  3D Vector
// ============================================================
struct Vec3 {
    float x = 0.f, y = 0.f, z = 0.f;

    Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vec3 operator*(float s) const { return { x * s, y * s, z * s }; }

    float Length() const { return std::sqrtf(x * x + y * y + z * z); }
    float Distance(const Vec3& o) const { return (*this - o).Length(); }
};

// ============================================================
//  2D Vector (screen space)
// ============================================================
struct Vec2 {
    float x = 0.f, y = 0.f;

    Vec2 operator-(const Vec2& o) const { return { x - o.x, y - o.y }; }
    Vec2 operator+(const Vec2& o) const { return { x + o.x, y + o.y }; }
    Vec2 operator*(float s) const { return { x * s, y * s }; }

    float Length() const { return std::sqrtf(x * x + y * y); }
};

// ============================================================
//  4x4 View Matrix
// ============================================================
struct Matrix4 {
    float m[4][4]{};
};

// ============================================================
//  Roblox Traversal Helpers
// ============================================================
namespace roblox {
    // Resolve the DataModel from the base address
    uintptr_t GetDataModel(const Memory& mem);

    // Get a service from DataModel children by class name
    uintptr_t GetService(const Memory& mem, uintptr_t dataModel, const std::string& serviceName);

    // Get the class name of an instance
    std::string GetClassName(const Memory& mem, uintptr_t instance);

    // Get the Name property of an instance
    std::string GetName(const Memory& mem, uintptr_t instance);

    // Iterate children of an instance, call fn(childAddr) for each
    void ForEachChild(const Memory& mem, uintptr_t instance, void(*fn)(const Memory&, uintptr_t, void*), void* userData);

    // Find a child by name
    uintptr_t FindFirstChild(const Memory& mem, uintptr_t instance, const std::string& name);

    // Read a Vec3 position from a Part's CFrame
    Vec3 GetPartPosition(const Memory& mem, uintptr_t part);

    // Read the camera view matrix
    Matrix4 GetViewMatrix(const Memory& mem, uintptr_t camera);

    // World-to-screen projection
    bool WorldToScreen(const Vec3& world, const Matrix4& vm, float screenW, float screenH, Vec2& out);
}

// ============================================================
//  Feature Settings (shared state)
// ============================================================
struct FeatureSettings {
    // Aimbot
    bool aimbotEnabled = false;
    float aimbotSmoothness = 5.0f;      // 1 = instant snap, higher = smoother
    float aimbotFov = 250.0f;            // FOV circle radius in pixels
    int aimbotKeybind = VK_RBUTTON;       // Right mouse button
    bool aimbotKeyHeld = false;
    int aimbotTargetBone = 0;             // 0=Head, 1=Torso, 2=HumanoidRootPart
    bool aimbotTeamCheck = false;

    // Speed Hack
    bool speedEnabled = false;
    float speedValue = 16.0f;            // Default Roblox walk speed
    float originalSpeed = 16.0f;

    // Status
    bool attached = false;
    std::string statusText = "Waiting for Roblox...";

    // Internal references (resolved at runtime)
    uintptr_t dataModel = 0;
    uintptr_t workspace = 0;
    uintptr_t players = 0;
    uintptr_t localPlayer = 0;
    uintptr_t camera = 0;
};

// ============================================================
//  Feature Logic
// ============================================================
namespace features {
    // Called every frame from the render thread
    void Update(Memory& mem, FeatureSettings& settings);

    // Try to attach to Roblox and resolve base pointers
    bool TryAttach(Memory& mem, FeatureSettings& settings);

    // Refresh internal pointers (LocalPlayer, Camera, etc.)
    void RefreshPointers(Memory& mem, FeatureSettings& settings);

    // Run aimbot logic
    void RunAimbot(Memory& mem, FeatureSettings& settings);

    // Run speed hack logic
    void RunSpeedHack(Memory& mem, FeatureSettings& settings);
}
