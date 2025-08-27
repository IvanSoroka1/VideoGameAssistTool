#include <Windows.h>
#include <vector>

struct myClass {
    DWORD address;
    BYTE a;
    DWORD b;
    BYTE* c;
    int size;
};
std::vector <myClass> idk2;

DWORD protectMemory(DWORD address, DWORD prot, DWORD size) {
    DWORD oldProt;
    VirtualProtect((LPVOID)address, size, prot, &oldProt);
    return oldProt;
}


template<typename T>
void writeMemory(DWORD address, T value)
{
    *((T*)address) = value;
}


template<typename T>
T readAndWrite(DWORD address, T value) {
    T temp = *((T*)address);
    *((T*)address) = value;
    return temp;
}

void writeMemoryWithProtection(DWORD address, BYTE* values, int size) {
    auto oldProtection = protectMemory(address, PAGE_EXECUTE_READWRITE, size);
    memcpy((DWORD*)address, values, size);
    protectMemory(address, oldProtection, size);
}
template<typename T>
DWORD protectMemory(DWORD address, DWORD prot)
{
    DWORD oldProt;
    VirtualProtect((LPVOID)address, sizeof(T), prot, &oldProt);
    return oldProt;
}
template<typename T>
void writeMemoryWithProtection(DWORD address, T value)
{
    auto oldProtection = protectMemory<T>(address, PAGE_EXECUTE_READWRITE);
    *((T*)address) = value;
    protectMemory<T>(address, oldProtection);
}
template<typename T>
T readMemory(DWORD address)
{
    return *((T*)address);
}

DWORD hookWithJump(DWORD hookAt, DWORD newFunc, int size)
{
    myClass idk;
    if (size > 12) // shouldn't ever have to replace 12+ bytes
        return 0;
    DWORD newOffset = newFunc - hookAt - 5;
    auto oldProtection =
        protectMemory(hookAt, PAGE_EXECUTE_READWRITE, size);
    idk.a = readAndWrite<BYTE>(hookAt, 0xE9);

    idk.b = readAndWrite<DWORD>(hookAt + 1, newOffset);
    if (size - 5 > 0) {
        idk.c = new BYTE[size - 5];
        for (int i = 5; i < size; i++)
            idk.c[i - 5] = readAndWrite<BYTE>(hookAt + i, 0x90);
    }
    idk.size = size;
    idk.address = hookAt;
    idk2.push_back(idk);
    protectMemory(hookAt, oldProtection, size);
    return hookAt + size;
}

std::vector<std::pair<DWORD, DWORD>>myOriginalFuncs;
void restoreHook() {
    for (auto& abc : idk2)
    {
        auto oldProt = protectMemory(abc.address, PAGE_EXECUTE_READWRITE, abc.size);
        writeMemory<BYTE>(abc.address, abc.a);
        writeMemory<DWORD>(abc.address + 1, abc.b);
        if (abc.size > 5) {
            for (int i = 5; i < abc.size; ++i)
                writeMemory<BYTE>(abc.address + 5, abc.c[i - 5]);
            delete[abc.size - 5]abc.c;
        }
        protectMemory(abc.address, oldProt, abc.size);
        // pop from idk2???
    }
    for (auto& pair : myOriginalFuncs)
        writeMemoryWithProtection<DWORD>(pair.first, pair.second);

}




DWORD callHookAtE8(DWORD hookAt, DWORD newFunc)
{
    DWORD newOffset = newFunc - hookAt - 5;
    DWORD originalOffset = readMemory<DWORD>(hookAt + 1);
    writeMemoryWithProtection<DWORD>(hookAt + 1, newOffset);
    myOriginalFuncs.push_back(std::make_pair(hookAt + 1, originalOffset));
    return originalOffset + hookAt + 5;
}