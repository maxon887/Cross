#pragma once

void* StaticAlloc(cross::S64 size, const char* filename, cross::U64 line);
void* StaticReAlloc(void* pointer, cross::S64 size, const char* filename, cross::U64 line);
void StaticFree(void* pointer);

#define CROSS_ALLOC(size) StaticAlloc(size, __FILE__, __LINE__)
#define CROSS_REALLOC(pointer, size) StaticReAlloc(pointer, size, __FILE__, __LINE__)
#define CROSS_FREE(pointer) StaticFree(pointer)

#ifdef CROSS_MEMORY_PROFILE

#define CREATE new(__FILE__, __LINE__)
#define DESTROY(x) cross::Destroy(x)

void* operator new(size_t size, const char* filename, cross::U64 line);
void* operator new[](size_t size, const char* filename, cross::U64 line);
void operator delete(void* p, const char* filename, cross::U64 line);
void operator delete[](void* p, const char* filename, cross::U64 line);

namespace cross{

class MemoryManager {
public:
	static bool dead;
	
	static MemoryManager* Instance();
	void* Alloc(U64 size, const char* filename, U64 line);
	void* ReAlloc(void* pointer, U64 size, const char* filename, U64 line);
	void Free(void* address);
	void Dump();

	U64 AllocatedMemory() const;

private:
	struct Header {
		Header* next = nullptr;
		Header* prev = nullptr;
		U64 size = 0;
		const char* filename = nullptr;
		U64 line = 0;

		Header(U64 size, const char* filename, U64 line) {
			this->size = size;
			this->filename = filename;
			this->line = line;
			this->next = nullptr;
		}
	};

	static const U64 check_code;
	static MemoryManager instance;

	Header* first = nullptr;
	Header* last = nullptr;
	U64 total_allocated_bytes = 0;

	MemoryManager();
	~MemoryManager();

	void SanityCheck();
	bool CheckObjectCorruption(Header* header);
	void Log(const char* msg, ...);
};

template<class T>
void Destroy(const T* p) {
	if(p) {
		p->~T();
		MemoryManager::Instance()->Free((void*)p);
	}
}

}

#else
#define CREATE new
#define DESTROY(x) delete x
#endif