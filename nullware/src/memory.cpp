#include "memory.h"

Memory::~Memory() {
    Detach();
}

bool Memory::Attach(const std::wstring& processName) {
    m_processId = FindProcessId(processName);
    if (m_processId == 0)
        return false;

    m_processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, m_processId);
    if (!m_processHandle)
        return false;

    m_baseAddress = FindModuleBase(m_processId, processName);
    return m_baseAddress != 0;
}

void Memory::Detach() {
    if (m_processHandle) {
        CloseHandle(m_processHandle);
        m_processHandle = nullptr;
    }
    m_processId = 0;
    m_baseAddress = 0;
}

bool Memory::IsAttached() const {
    if (!m_processHandle || !m_processId)
        return false;

    DWORD exitCode = 0;
    if (!GetExitCodeProcess(m_processHandle, &exitCode))
        return false;

    return exitCode == STILL_ACTIVE;
}

std::string Memory::ReadString(uintptr_t address, size_t maxLength) const {
    std::string result(maxLength, '\0');
    ReadProcessMemory(m_processHandle, reinterpret_cast<LPCVOID>(address), result.data(), maxLength, nullptr);
    size_t nullPos = result.find('\0');
    if (nullPos != std::string::npos)
        result.resize(nullPos);
    return result;
}

uintptr_t Memory::ReadPointerChain(uintptr_t base, const std::vector<uintptr_t>& offsets) const {
    uintptr_t current = base;
    for (size_t i = 0; i < offsets.size(); i++) {
        if (i < offsets.size() - 1) {
            current = Read<uintptr_t>(current + offsets[i]);
            if (current == 0) return 0;
        } else {
            current += offsets[i];
        }
    }
    return current;
}

DWORD Memory::FindProcessId(const std::wstring& processName) const {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);

    DWORD pid = 0;
    if (Process32FirstW(snapshot, &pe)) {
        do {
            if (processName == pe.szExeFile) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snapshot, &pe));
    }

    CloseHandle(snapshot);
    return pid;
}

uintptr_t Memory::FindModuleBase(DWORD processId, const std::wstring& moduleName) const {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processId);
    if (snapshot == INVALID_HANDLE_VALUE)
        return 0;

    MODULEENTRY32W me;
    me.dwSize = sizeof(me);

    uintptr_t base = 0;
    if (Module32FirstW(snapshot, &me)) {
        do {
            if (moduleName == me.szModule) {
                base = reinterpret_cast<uintptr_t>(me.modBaseAddr);
                break;
            }
        } while (Module32NextW(snapshot, &me));
    }

    CloseHandle(snapshot);
    return base;
}
