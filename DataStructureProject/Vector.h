#pragma once

#include <iostream>

template<typename T>
class Vector
{
public:
	Vector() : size(0), capacity(2)
	{
		// 내부 저장 공간 할당
		data = new T[capacity];
	}

	// 복사 생성자
	Vector(const Vector& other)
	{
		size = other.size;
		capacity = other.capacity;
		data = new T[capacity];
		for (int i = 0; i < size; ++i)
			data[i] = other.data[i];
	}

	// 복사 대입 연산자
	Vector& operator=(const Vector& other)
	{
		if (this != &other)
		{
			Clear();
			delete[] data;
			size = other.size;
			capacity = other.capacity;
			data = new T[capacity];
			for (int i = 0; i < size; ++i)
				data[i] = other.data[i];
		}
		return *this;
	}

	// 이동 생성자
	Vector(Vector&& other) noexcept
		: data(other.data), size(other.size), capacity(other.capacity)
	{
		other.data = nullptr;
		other.size = 0;
		other.capacity = 0;
	}

	// 이동 대입 연산자
	Vector& operator=(Vector&& other) noexcept
	{
		if (this != &other)
		{
			Clear();
			delete[] data;

			data = other.data;
			size = other.size;
			capacity = other.capacity;

			other.data = nullptr;
			other.size = 0;
			other.capacity = 0;
		}
		return *this;
	}

	// RAII
	~Vector()
	{
		if (data) /* if (data != nullptr) */
		{
			delete[] data;
		}
	}

	// 데이터 추가 함수
	void PushBack(const T& value)
	{
		if (size == capacity)
		{
			ReAllocate(capacity * 2);
		}

		// 저장된 마지막 요소 다음 위치에 새로운 값 저장
		data[size++] = value;
	}

	// RValue Reference
	void PushBack(T&& value)
	{
		if (size == capacity)
		{
			ReAllocate(capacity * 2);
		}
		// 핵심. Move Semantic
		data[size++] = std::move(value);
	}

	// 마지막 요소 삭제
	void PopBack()
	{
		if (size > 0)
		{
			--size;
			// T가 클래스 타입이면 소멸자 호출
			// 예: std::string 같은 경우 자동 호출됨
			data[size].~T();
		}
	}

	// 모든 요소 제거
	void Clear()
	{
		for (int i = 0; i < size; ++i)
		{
			data[i].~T();  // 클래스 타입일 때 소멸자 호출
		}
		size = 0;
	}

	// 저장된 요소 개수 반환
	int Size() const
	{
		return size;
	}

	// 접근 및 설정을 위한 인덱스 연산자 오버로딩
	T& operator[](int index)
	{
		if (index < 0 || index >= size)
		{
			__debugbreak();
		}
		return data[index];
	}

	// 접근 및 설정을 위한 인덱스 연산자 오버로딩
	const T& operator[](int index) const
	{
		// 예외 처리(Out of Index/Range)
		if (index < 0 || index >= size)
		{
			// 디버그 모드에서 동작하며 중단점이 설정됨
			__debugbreak();
		}
		return data[index];
	}

	// 접근 함수/설정 함수
	T& At(int index)
	{
		if (index < 0 || index >= size)
		{
			__debugbreak();
		}
		return data[index];
	}

	void Set(int index, const T& value)
	{
		if (index < 0 || index >= size)
		{
			__debugbreak();
		}
		data[index] = value;
	}

private:
	void ReAllocate(int newCapacity)
	{
		// 1. 새로운 공간 할당 (크기 확장해서)

		// 기존 크기에 2배 확장.
		T* newBlock = new T[newCapacity];

		// 2. 기존 값 복사/이동.
		for (int i = 0; i < capacity; ++i)
		{
			newBlock[i] = std::move(data[i]);
		}

		delete[] data;
		data = newBlock;
		capacity = newCapacity;
	}
private:
	// 자료 컨테이트
	T* data = nullptr;

	// 배열에 실제로 저장된 요소의 수
	int size = 0;

	// 미리 확보해둔 저장 공간의 크기
	int capacity = 0;

};