#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "MemMan.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <string>
#include <strings.h>
#include <sys/uio.h>

namespace
{
	std::string narrow(const wchar_t* wide)
	{
		std::string out;
		for (; wide && *wide; ++wide)
		{
			if (*wide < 128)
				out.push_back(static_cast<char>(*wide));
		}
		return out;
	}
}

MemMan::MemMan() : handle(-1)
{
}

MemMan::~MemMan()
{
}

uintptr_t MemMan::getProcess(const wchar_t* proc)
{
	const std::string wanted = narrow(proc);
	DIR* dir = opendir("/proc");
	if (!dir)
		return 0;

	uintptr_t found = 0;
	dirent* entry;
	while ((entry = readdir(dir)) != nullptr)
	{
		if (entry->d_name[0] < '0' || entry->d_name[0] > '9')
			continue;
		std::ifstream comm(std::string("/proc/") + entry->d_name + "/comm");
		std::string name;
		if (!std::getline(comm, name))
			continue;
		if (strcasecmp(name.c_str(), wanted.c_str()) == 0)
		{
			found = static_cast<uintptr_t>(std::strtoul(entry->d_name, nullptr, 10));
			break;
		}
	}
	closedir(dir);

	if (found != 0)
		handle = static_cast<int>(found);
	return found;
}

uintptr_t MemMan::getModule(uintptr_t procId, const wchar_t* modName)
{
	const std::string wanted = narrow(modName);
	std::ifstream maps("/proc/" + std::to_string(procId) + "/maps");
	if (!maps)
		return 0;

	uintptr_t base = 0;
	std::string line;
	while (std::getline(maps, line))
	{
		unsigned long long start = 0;
		unsigned long long end = 0;
		unsigned long long offset = 0;
		unsigned long long inode = 0;
		char perms[8] = {};
		char dev[16] = {};
		char path[4096] = {};
		const int matched = std::sscanf(line.c_str(), "%llx-%llx %7s %llx %15s %llu %4095[^\n]",
			&start, &end, perms, &offset, dev, &inode, path);
		if (matched < 7)
			continue;

		const char* p = path;
		while (*p == ' ' || *p == '\t')
			++p;
		const char* slash = std::strrchr(p, '/');
		const char* name = slash ? slash + 1 : p;
		if (strcasecmp(name, wanted.c_str()) != 0)
			continue;

		const uintptr_t candidate = static_cast<uintptr_t>(start) - static_cast<uintptr_t>(offset);
		if (base == 0 || candidate < base)
			base = candidate;
	}
	return base;
}

uintptr_t MemMan::getAddress(uintptr_t addr, std::vector<uintptr_t> vect)
{
	for (unsigned int i = 0; i < vect.size(); i++)
	{
		readMemory(addr, &addr, sizeof(addr));
		addr += vect[i];
	}
	return addr;
}

bool MemMan::readMemory(uintptr_t addr, void* buf, size_t size)
{
	iovec local = { buf, size };
	iovec remote = { reinterpret_cast<void*>(addr), size };
	return process_vm_readv(handle, &local, 1, &remote, 1, 0) == static_cast<ssize_t>(size);
}

bool MemMan::writeMemory(uintptr_t addr, const void* buf, size_t size)
{
	iovec local = { const_cast<void*>(buf), size };
	iovec remote = { reinterpret_cast<void*>(addr), size };
	return process_vm_writev(handle, &local, 1, &remote, 1, 0) == static_cast<ssize_t>(size);
}
