// ���������� � ���������� ���������� �����
// ���� ������������ ��������: 
// - ������� ��������, 
// - ���������� ��������, 
// - �������� �������� �������� (��� ��������)
// - �������� �� �������, 
// - ��������� ���������� ��������� � �����
// - ������� �����
// ��� ������� � ������ ���� ������ �������������� ������
#ifndef __STACK_H__
#define __STACK_H__

#include <cstddef>
#include <algorithm> 
#include <stdexcept>
#include <climits>

template <typename T>
class TStack
{
	int top;
	size_t memSize;
	T* pMem;
public:

	TStack() : top(-1), memSize(1), pMem(new T[memSize]) { }
	TStack(const TStack& m): top(m.top), memSize(m.memSize), pMem(new T[memSize]){
		for (int i = 0; i <= top; i++)
			pMem[i] = m.pMem[i];
	}

	~TStack() { delete[] pMem; }

	size_t size() const { return static_cast<size_t>(top + 1); }
	bool IsEmpty() const { return top == -1; }

	T Top() const {
		if (IsEmpty()) {
			throw std::out_of_range("stack is empty");
		}
		return pMem[top];
	}
	void Pop() { 
		if (IsEmpty()) {
			throw std::out_of_range("stack is empty");
		}
		--top;
	}
	void Push(const T& val) {
		if (top == static_cast<int>(memSize) - 1) {
			if (memSize > static_cast<size_t>(INT_MAX) / 2) {
				throw std::out_of_range("capacity overflow");
			}
			T* tmpMem = new T[memSize * 2];
			std::copy(pMem, pMem + (top + 1), tmpMem);
			delete[] pMem;
			pMem = tmpMem;
			memSize *= 2;
		}
		pMem[++top] = val;
	}

	void Clear() noexcept { top = -1; }

	TStack& operator=(const TStack& m) {
		if (this == &m) return *this;

		delete[] pMem;
		top = m.top;
		memSize = m.memSize;
		pMem = new T[memSize];
		for (int i = 0; i <= top; i++)
			pMem[i] = m.pMem[i];
		return *this;
	}

};

#endif