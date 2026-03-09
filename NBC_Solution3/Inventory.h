#pragma once

#include <iostream>
#include <algorithm>
#include "Item.h"

using namespace std;

template<typename T>
bool compareItemsByPrice(const T& a, const T& b) 
{
	return a.GetPrice() < b.GetPrice();
}



template<typename T>
class Inventory
{
private:
	T* pItems_;
	int capacity_;
	int size_;

public:
	void AddItem(const T& item);
	void RemoveLastItem();
	void Assign(const Inventory<T>& other);
	void Resize(int newcapacity);
	void SortItems();

	int GetSize() const { return size_; }
	int GetCapacity() const { return capacity_; }

	void PrintAllItems() const;

public:
	Inventory(int _size = 10);
	Inventory(const Inventory<T>& other);
	~Inventory();
};


template<typename T>
Inventory<T>::Inventory(int capacity)
	: size_(0)
{
	capacity_ = capacity;

	if (capacity_ <= 0)
		capacity_ = 1;

	pItems_ = new T[capacity_];
}

template<typename T>
Inventory<T>::Inventory(const Inventory<T>& other)
{
	capacity_ = other.capacity_;
	size_ = other.size_;

	pItems_ = new T[capacity_];

	for (int i = 0; i < size_; ++i)
	{
		pItems_[i] = other.pItems_[i];
	}

	cout << "인벤토리 복사 완료" << endl;
}

template<typename T>
Inventory<T>::~Inventory()
{
	delete[] pItems_;
	pItems_ = nullptr;
}

template<typename T>
void Inventory<T>::AddItem(const T& item)
{
	// 남은 인벤토리 확인
	if (capacity_ <= size_)
	{
		// 부족하면 경고문을 띄우고 끝냄
		cout << "인벤토리가 꽉 찼습니다! 인벤토리 크기를 늘립니다!" << endl;
		
		Resize(capacity_ * 2);
	}

	// 아이템을 배열에 추가 후 사이즈 늘리기
	pItems_[size_++] = item;
}

template<typename T>
void Inventory<T>::RemoveLastItem()
{
	// 이미 비어있을 경우 체크
	if (size_ <= 0)
	{
		cout << "인벤토리가 비어있습니다." << endl;
	}
	else
	{
		--size_;
	}
}

template<typename T>
void Inventory<T>::Assign(const Inventory<T>& other)
{
	// 공간할당이 필요한지 확인
	if (capacity_ <= other.size_)
	{
		// 공간 재할당이 필요하다면 필요한 사이즈만큼 재할당 이후 기존 메모리 삭제
		T* newdata = new T[other.size_];
		delete[] pItems_;

		pItems_ = newdata;
		capacity_ = other.size_;
	}

	// 데이터 복사
	size_ = other.size_;

	for (int i = 0; i < size_; ++i)
	{
		pItems_[i] = other.pItems_[i];
	}


}

template<typename T>
void Inventory<T>::Resize(int newcapacity)
{
	T* newdata = new T[newcapacity];

	for (int i = 0; i < size_; ++i)
	{
		// 새로만든 크기보다 기존이더 크다면 그이후 데이터는 날림
		if (newcapacity < size_)
			break;

		newdata[i] = pItems_[i];
	}
	delete[] pItems_;

	pItems_ = newdata;
	capacity_ = newcapacity;
}

template<typename T>
void Inventory<T>::SortItems()
{
	sort(pItems_, pItems_ + size_, compareItemsByPrice<T>);
	cout << "인벤토리가 오름차순으로 정렬되었습니다." << endl;
}


template<typename T>
void Inventory<T>::PrintAllItems() const
{
	for (int i = 0; i <= size_ - 1; ++i)
	{
		pItems_[i].PrintInfo();
	}
}