#include "Cross.h"
#include "MemoryManager.h"

#include <cstdlib>

#ifdef CROSS_MEMORY_PROFILE

#include <cstdio>
#include <cstdarg>
#include <mutex>
#include <cstring>
#include <cassert>
#include <new>

using namespace cross;

#ifdef WIN
#   include "Windows.h"
#endif

std::mutex mut;

void* operator new(size_t size, const char* filename, U64 line) {
	return MemoryManager::Instance()->Alloc(size, filename, line);
}

void* operator new[](size_t size, const char* filename, U64 line) {
	return MemoryManager::Instance()->Alloc(size, filename, line);
}

void operator delete(void* p, const char* filename, cross::U64 line) {
	MemoryManager::Instance()->Free(p);
}

void operator delete[](void* p, const char* filename, cross::U64 line) {
	MemoryManager::Instance()->Free(p);
}


const U64				MemoryManager::check_code	= 0x12345678;
bool					MemoryManager::dead			= true;
MemoryManager			MemoryManager::instance;

MemoryManager* MemoryManager::Instance() {
	return &instance;
}

MemoryManager::MemoryManager() { }

MemoryManager::~MemoryManager() {
	dead = true;
}

void* MemoryManager::Alloc(U64 size, const char* filename, U64 line) {
	if(!dead) {
		mut.lock();
		total_allocated_bytes += size;
		Header* header = (Header*)malloc(sizeof(Header) + size + sizeof(check_code));
		header = new (header) Header(size, filename, line);
		if(!first) {
			first = header;
			last = header;
		} else {
			header->prev = last;
			last->next = header;
			last = header;
		}

		memcpy((char*)header + sizeof(Header) + size, &check_code, 4);

		mut.unlock();
		return header + 1;
	} else {
		return malloc((Size)size);
	}
}

void* MemoryManager::ReAlloc(void* address, U64 size, const char* filename, U64 line) {
	if(!dead) {
		mut.lock();
		if(address == nullptr) {
			mut.unlock();
			return realloc(address, (Size)size);
		}
		Header* header = (Header*)address - 1;
		Header* oldHeader = header;
		CheckObjectCorruption(header);
		total_allocated_bytes = total_allocated_bytes - header->size + size;
		Header headerCopy = *header;
		header = (Header*)realloc(header, sizeof(Header) + size + sizeof(check_code));
		if(first == oldHeader) {
			first = header;
		}
		if(last == oldHeader) {
			last = header;
		}
		*header = headerCopy;
		header->size = size;
		header->filename = filename;
		header->line = line;

		if(headerCopy.next) {
			headerCopy.next->prev = header;
		}
		if(headerCopy.prev) {
			headerCopy.prev->next = header;
		}
		memcpy((char*)header + sizeof(Header) + size, &check_code, 4);

		mut.unlock();
		return header + 1;
	} else {
		return realloc(address, (Size)size);
	}
}

void MemoryManager::Free(void* address) {
	if(!dead) {
		mut.lock();
		if(address == nullptr) {
			mut.unlock();
			return;
		}
		Header* header = (Header*)address - 1;
		CheckObjectCorruption(header);
		total_allocated_bytes -= header->size;
		if(header == first) {
			first = header->next;
		}
		if(header == last) {
			last = header->prev;
		}
		if(header->prev) {
			header->prev->next = header->next;
		}
		if(header->next) {
			header->next->prev = header->prev;
		}

		free(header);
		mut.unlock();
	} else {
		free(address);
	}
}

void MemoryManager::Dump() {
	SanityCheck();
	U64 totalBytes = 0;
	Header* iter = first;
	while(iter != nullptr) {
		Log("0x%08X: %llu bytes(%s: %llu)\n",
			(U64)(iter + 1),
			iter->size,
			iter->filename,
			iter->line);
		totalBytes += iter->size;
		iter = iter->next;
	}
	assert(totalBytes == total_allocated_bytes);
	if(totalBytes != 0) {
		Log("Memory leak detected. Total - %llu bytes\n", totalBytes);
		assert(false);
	} else {
		Log("No memory leak detected\n");
	}
}

U64 MemoryManager::AllocatedMemory() const {
	return total_allocated_bytes;
}

void MemoryManager::SanityCheck() {
	U64 count = 0;
	Header* iter = first;
	while(iter != nullptr) {
		if(!CheckObjectCorruption(iter)) {
			count++;
		}
		iter = iter->next;
	}
	if(count != 0) {
		Log("Sanity Check failed\nTotal: %d corrupted buffers\n", count);
		assert(false);
	}
}

bool MemoryManager::CheckObjectCorruption(Header* header) {
	if(memcmp((char*)header + sizeof(Header) + header->size, &check_code, 4) != 0) {
		Log("Memory corrupted at %08llX: %d bytes(%s: %d)\n",
			(U64)(header + 1),
			header->size,
			header->filename,
			header->line);
		assert(false);
		return false;
	} else {
		return true;
	}
}

void MemoryManager::Log(const char* msg, ...) {
	va_list params;
	constexpr int BufferSize = 4096;
	char buffer[BufferSize];
	va_start(params, msg);
	vsnprintf(buffer, BufferSize, msg, params);
#ifdef WIN
	OutputDebugStringA(buffer);
#else
	printf("%s", buffer);
#endif
	va_end(params);
}

void* StaticAlloc(cross::S64 size, const char* filename, U64 line) {
	void* result = MemoryManager::Instance()->Alloc(size, filename, line);
	return result;
}

void* StaticReAlloc(void* pointer, cross::S64 size, const char* filename, U64 line) {
	void* result = MemoryManager::Instance()->ReAlloc(pointer, size, filename, line);
	return result;
}
void StaticFree(void* pointer) {
	MemoryManager::Instance()->Free(pointer);
}


#else

void* StaticAlloc(cross::S64 size, const char* filename, cross::U64 line) {
	return malloc((cross::Size)size);
}

void* StaticReAlloc(void* pointer, cross::S64 size, const char* filename, cross::U64 line) {
	return realloc(pointer, (cross::Size)size);
}
void StaticFree(void* pointer) {
	free(pointer);
}

#endif
