#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include <string>
#include <vector>
#include <cstdint>

class Memory {
public:
    Memory() = default;
    ~Memory();

    bool Attach(const std::wstring& processName);
    void Detach();
    bool IsAttached() const;

    DWORD GetProcessId() const { return m_processId; }
    uintptr_t GetBaseAddress() const { return m_baseAddress; }

    template<typename T>
    T Read(uintptr_t address) const {
        T value{};
        ReadProcessMemory(m_processHandle, reinterpret_cast<LPCVOID>(address), &value, sizeof(T), nullptr);
        return value;
    }

    template<typename T>
    bool Write(uintptr_t address, const T& value) const {
        return WriteProcessMemory(m_processHandle, reinterpret_cast<LPVOID>(address), &value, sizeof(T), nullptr);
    }

    bool ReadBytes(uintptr_t address, void* buffer, size_t size) const {
        return ReadProcessMemory(m_processHandle, reinterpret_cast<LPCVOID>(address), buffer, size, nullptr);
    }

    std::string ReadString(uintptr_t address, size_t maxLength = 256) const;

    // Read a pointer chain: base -> [base + off1] -> [prev + off2] -> ...
    uintptr_t ReadPointerChain(uintptr_t base, const std::vector<uintptr_t>& offsets) const;

private:
    DWORD m_processId = 0;
    HANDLE m_processHandle = nullptr;
    uintptr_t m_baseAddress = 0;

    DWORD FindProcessId(const std::wstring& processName) const;
    uintptr_t FindModuleBase(DWORD processId, const std::wstring& moduleName) const;
};
