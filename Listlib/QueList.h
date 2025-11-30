#pragma once
#include <iostream>
#include <fstream>
#include <algorithm>

template <class T>
class TQueue
{
protected:
  struct TQueueNode
  {
    T data;
    TQueueNode* next;
    TQueueNode(const T& value) : data(value), next(nullptr) {}
  };

  TQueueNode* front;
  TQueueNode* rear;
  size_t count;

public:
  TQueue();
  TQueue(size_t initialCapacity); 
  TQueue(const TQueue& other);
  TQueue(TQueue&& other);
  ~TQueue();

  size_t GetCapacity(); 
  size_t GetFront(); 
  size_t GetRear();
  size_t GetCount();
  TQueueNode* GetMemory(); 

  void Put(const T& value);
  T Get();
  bool IsEmpty() const;
  bool IsFull() const;

  TQueue& operator=(const TQueue& other);
  TQueue& operator=(TQueue&& other);
  bool operator==(const TQueue& other) const;
  bool operator!=(const TQueue& other) const;

  template <class U>
  friend std::ostream& operator<<(std::ostream& os, const TQueue<U>& queue);

  template <class U>
  friend std::istream& operator>>(std::istream& is, TQueue<U>& queue);

  void SaveToFile(const std::string& filename) const;
  void LoadFromFile(const std::string& filename);
  T FindMin() const;
};

template <class T>
TQueue<T>::TQueue() : front(nullptr), rear(nullptr), count(0)
{
}

template <class T>
TQueue<T>::TQueue(size_t initialCapacity) : front(nullptr), rear(nullptr), count(0)
{
}

template <class T>
TQueue<T>::TQueue(const TQueue& other) : front(nullptr), rear(nullptr), count(0)
{
  if (!other.IsEmpty())
  {
    TQueueNode* current = other.front;
    while (current != nullptr)
    {
      Put(current->data);
      current = current->next;
    }
  }
}

template <class T>
TQueue<T>::TQueue(TQueue&& other) : front(other.front), rear(other.rear), count(other.count)
{
  other.front = nullptr;
  other.rear = nullptr;
  other.count = 0;
}

template <class T>
TQueue<T>::~TQueue()
{
  while (!IsEmpty())
  {
    Get();
  }
}

template <class T>
size_t TQueue<T>::GetCapacity()
{
  return count;
}

template <class T>
size_t TQueue<T>::GetFront()
{
  return 0; 
}

template <class T>
size_t TQueue<T>::GetRear()
{
  return count;
}

template <class T>
size_t TQueue<T>::GetCount()
{
  return count;
}

template <class T>
typename TQueue<T>::TQueueNode* TQueue<T>::GetMemory()
{
  return front; 
}

template <class T>
void TQueue<T>::Put(const T& value)
{
  TQueueNode* newNode = new TQueueNode(value);

  if (IsEmpty())
  {
    front = rear = newNode;
  }
  else
  {
    rear->next = newNode;
    rear = newNode;
  }
  count++;
}

template <class T>
T TQueue<T>::Get()
{
  if (IsEmpty())
  {
    throw ("Queue is empty");
  }

  TQueueNode* temp = front;
  T value = temp->data;

  front = front->next;
  if (front == nullptr)
  {
    rear = nullptr;
  }

  delete temp;
  count--;
  return value;
}

template <class T>
bool TQueue<T>::IsEmpty() const
{
  return front == nullptr;
}

template <class T>
bool TQueue<T>::IsFull() const
{
  return false; 
}

template <class T>
TQueue<T>& TQueue<T>::operator=(const TQueue& other)
{
  if (this != &other)
  {
  
    while (!IsEmpty())
    {
      Get();
    }

    TQueueNode* current = other.front;
    while (current != nullptr)
    {
      Put(current->data);
      current = current->next;
    }
  }
  return *this;
}

template <class T>
TQueue<T>& TQueue<T>::operator=(TQueue&& other)
{
  if (this != &other)
  {
    while (!IsEmpty())
    {
      Get();
    }

    front = other.front;
    rear = other.rear;
    count = other.count;

    other.front = nullptr;
    other.rear = nullptr;
    other.count = 0;
  }
  return *this;
}

template <class T>
bool TQueue<T>::operator==(const TQueue& other) const
{
  if (count != other.count)
  {
    return false;
  }

  TQueueNode* current1 = front;
  TQueueNode* current2 = other.front;

  while (current1 != nullptr && current2 != nullptr)
  {
    if (current1->data != current2->data)
    {
      return false;
    }
    current1 = current1->next;
    current2 = current2->next;
  }

  return true;
}

template <class T>
bool TQueue<T>::operator!=(const TQueue& other) const
{
  return !(*this == other);
}

template <class T>
std::ostream& operator<<(std::ostream& os, const TQueue<T>& queue)
{
  typename TQueue<T>::TQueueNode* current = queue.front;
  while (current != nullptr)
  {
    os << current->data << " ";
    current = current->next;
  }
  return os;
}

template <class T>
std::istream& operator>>(std::istream& is, TQueue<T>& queue)
{
  size_t inputCount;
  is >> inputCount;
  for (size_t i = 0; i < inputCount; ++i)
  {
    T value;
    is >> value;
    queue.Put(value);
  }
  return is;
}

template <class T>
void TQueue<T>::SaveToFile(const std::string& filename) const
{
  std::ofstream file(filename, std::ios::binary);
  if (!file)
  {
    throw ("Cannot open file for writing");
  }

  file.write(reinterpret_cast<const char*>(&count), sizeof(count));

  TQueueNode* current = front;
  while (current != nullptr)
  {
    file.write(reinterpret_cast<const char*>(&current->data), sizeof(T));
    current = current->next;
  }
}

template <class T>
void TQueue<T>::LoadFromFile(const std::string& filename)
{
  std::ifstream file(filename, std::ios::binary);
  if (!file)
  {
    throw ("Cannot open file for reading");
  }

  while (!IsEmpty())
  {
    Get();
  }

  size_t fileCount;
  file.read(reinterpret_cast<char*>(&fileCount), sizeof(fileCount));

  for (size_t i = 0; i < fileCount; ++i)
  {
    T value;
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
    Put(value);
  }
}

template <class T>
T TQueue<T>::FindMin() const
{
  if (IsEmpty())
  {
    throw ("Queue is empty");
  }

  T minElement = front->data;
  TQueueNode* current = front->next;

  while (current != nullptr)
  {
    if (current->data < minElement)
    {
      minElement = current->data;
    }
    current = current->next;
  }

  return minElement;
}
