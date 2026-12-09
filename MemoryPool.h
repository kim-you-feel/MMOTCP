#pragma once
#include <iostream>
#include <Windows.h>

#define MAX_MEMORY 40960

template<class T>
class MemoryPool
{
public:

#pragma pack(push, 1)
	struct Node
	{
		void* guard_front;
		T data;
		void* guard_back;
		Node* Next;
	};
#pragma pack(pop)

	MemoryPool(int cnt, bool bPlacementnew);
	~MemoryPool();

	T* Alloc();
	bool Free(T* Object);
	int	GetCapacityCount(void) { return m_iCapacity; }
	int	GetUseCount(void) { return m_iUseCount; }


private:
	Node* header;
	int m_iCapacity;
	int m_iUseCount;
	bool bPlacementnew;
	void* guard_num;

};

template<class T>
MemoryPool<T>::MemoryPool(int cnt, bool bPlacementnew) : m_iUseCount(0), m_iCapacity(cnt), bPlacementnew(bPlacementnew)
{
	if (bPlacementnew == true)
	{
		Node* Base = (Node*)malloc(sizeof(Node));
		guard_num = Base;

		Base->guard_front = guard_num;
		Base->guard_back = guard_num;

		Node* next = Base;
		for (int i = 0; i < cnt - 1; i++)
		{
			next->Next = (Node*)malloc(sizeof(Node));
			next = next->Next;
			next->guard_back = guard_num;
			next->guard_front = guard_num;
		}

		next->Next = nullptr;

		header = Base;
	}
	else
	{
		Node* Base = new Node;
		guard_num = Base;

		Base->guard_front = guard_num;
		Base->guard_back = guard_num;

		Node* next = Base;
		for (int i = 0; i < cnt - 1; i++)
		{
			next->Next = new Node;
			next = next->Next;
			next->guard_back = guard_num;
			next->guard_front = guard_num;
		}

		next->Next = nullptr;

		header = Base;
	}
}

template<class T>
MemoryPool<T>::~MemoryPool()
{
	Node* del;


	if (bPlacementnew == true)
	{
		if (m_iUseCount != 0)
		{
			// 예외
			std::cout << "MEMORYPOOL TERMINATE USECOUNT 0" << std::endl;
		}
		else
		{
			for (int i = 0; i < m_iCapacity - 1; i++)
			{
				del = header;
				header = header->Next;
				free(del);
			}
			free(header);
		}
	}
	else
	{


		if (m_iUseCount != 0)
		{
			// 예외
			std::cout << "MEMORYPOOL TERMINATE USECOUNT 0" << std::endl;
		}
		else
		{
			for (int i = 0; i < m_iCapacity - 1; i++)
			{
				del = header;
				header = header->Next;

				delete del;
			}
			delete header;
		}
	}
}

template<class T>
T* MemoryPool<T>::Alloc()
{
	if (MAX_MEMORY == m_iCapacity)
	{
		std::cout << "MAX MEMORY" << std::endl;
		//예외처리
	}

	if (header == nullptr)	// memory Pool이 다 찼을 경우.
	{
		Node* base;
		if (bPlacementnew == true) 
		{
			base = (Node*)malloc(sizeof(Node));
			new(&base->data) T;
			base->guard_front = guard_num;
			base->guard_back = guard_num;
			base->Next = nullptr;
		}
		else
		{
			base = new Node;
			base->guard_front = guard_num;
			base->guard_back = guard_num;
			base->Next = nullptr;
		}
		m_iCapacity += 1;
		m_iUseCount += 1;
		return &(base->data);
	}

	T* temp_data = &(header->data);

	if (bPlacementnew == true)
	{
		temp_data = new(temp_data) T;
	}

	header = header->Next;
	m_iUseCount += 1;

	return temp_data;

}

template<class T>
bool MemoryPool<T>::Free(T* Object)
{
	Node* tempObject = (Node*)((char*)Object - sizeof(void*));

	if (tempObject->guard_front != guard_num || tempObject->guard_back != guard_num)
	{
		//guard num error!!
		std::wcout << L"guard num error" << std::endl;
		return false;
	}

	if (bPlacementnew == true)
	{
		Object->~T();
	}

	tempObject->Next = header;
	header = tempObject;

	m_iUseCount -= 1;

	return true;

}

template<class T, class OriginalT = T>
class PoolAllocator
{
public:
	using value_type = T;

	static MemoryPool<T>* get_pool() {
		static MemoryPool<T> pool(10000, true);
		return &pool;
	}

	PoolAllocator() noexcept = default;

	template <class U, class origin>
	constexpr PoolAllocator(const PoolAllocator<U, origin>&) noexcept {}

	T* allocate(size_t n) { return get_pool()->Alloc(); }
	void deallocate(T* p, std::size_t n) noexcept { get_pool()->Free(p); }

	bool operator==(const PoolAllocator&) const { return true; }
	bool operator!=(const PoolAllocator&) const { return false; }

};