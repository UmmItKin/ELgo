#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

class MemMan
{
public:
	MemMan();
	~MemMan();
	template <class val>
	val readMem(uintptr_t addr)
	{
		val x{};
		readMemory(addr, &x, sizeof(x));
		return x;
	}
	template <class val>
	val writeMem(uintptr_t addr, val x)
	{
		writeMemory(addr, &x, sizeof(x));
		return x;
	}

	uintptr_t getProcess(const wchar_t*);
	uintptr_t getModule(uintptr_t, const wchar_t*);
	uintptr_t getAddress(uintptr_t, std::vector<uintptr_t>);

private:
	bool readMemory(uintptr_t, void*, size_t);
	bool writeMemory(uintptr_t, const void*, size_t);
#ifdef _WIN32
	void* handle;
#else
	int handle;
#endif
};
