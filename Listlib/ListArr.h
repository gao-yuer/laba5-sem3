#pragma once
#pragma once
#include <iostream>
#include <fstream>
#include <algorithm>

template <class T>
class TArrList
{
protected:
  int* next;
  T* data;
  int root;
  int size;
  int capacity;
  int free;

public:
  TArrList();
  TArrList(int initialCapacity);
  TArrList(std::initializer_list<T> init);
  TArrList(const TArrList& other);
  TArrList(TArrList&& other);
  ~TArrList();

  int GetSize() const;
  int GetCapacity() const;
  int GetRoot() const;
  int* GetNext() const;
  T* GetData() const;

  bool IsEmpty() const;
  bool IsFull() const;

  void PushFront(const T& value);
  void PushBack(const T& value);
  T PopFront();
  T PopBack();
  void InsertAfter(int index, const T& value);
  void Remove(int index);

  TArrList& operator=(const TArrList& other);
  TArrList& operator=(TArrList&& other);
  bool operator==(const TArrList& other) const;
  bool operator!=(const TArrList& other) const;
  T& operator[](int index);
  const T& operator[](int index) const;
  TArrList operator+(const TArrList& other) const;

  int begin() const;
  int end() const;
  int GetNextIndex(int current) const;

  //допы
  int Count(const T& value) const;
  TArrList<int> FindAll(const T& value) const;
  void SaveToFile(const std::string& filename) const;
  void LoadFromFile(const std::string& filename);

private:
  void Resize();
  int AllocateNode();
  void FreeNode(int index);
};

template <class T>
TArrList<T>::TArrList() : root(-1), size(0), capacity(10), free(0)
{
  next = new int[capacity];
  data = new T[capacity];

  for (int i = 0; i < capacity - 1; ++i)
  {
    next[i] = i + 1;
  }
  next[capacity - 1] = -1;
}

template <class T>
TArrList<T>::TArrList(int initialCapacity) : root(-1), size(0), capacity(initialCapacity), free(0)
{
  next = new int[capacity];
  data = new T[capacity];

  for (int i = 0; i < capacity - 1; ++i)
  {
    next[i] = i + 1;
  }
  next[capacity - 1] = -1;
}

template <class T>
TArrList<T>::TArrList(std::initializer_list<T> init) : root(-1), size(0), capacity(init.size() + 10), free(0)
{
  next = new int[capacity];
  data = new T[capacity];

  for (int i = 0; i < capacity - 1; ++i)
  {
    next[i] = i + 1;
  }
  next[capacity - 1] = -1;

  for (const auto& item : init)
  {
    PushBack(item);
  }
}

template <class T>
TArrList<T>::TArrList(const TArrList& other) : root(-1), size(0), capacity(other.capacity), free(0)
{
  next = new int[capacity];
  data = new T[capacity];

  for (int i = 0; i < capacity - 1; ++i)
  {
    next[i] = i + 1;
  }
  next[capacity - 1] = -1;

  int current = other.root;
  while (current != -1)
  {
    PushBack(other.data[current]);
    current = other.next[current];
  }
}

template <class T>
TArrList<T>::TArrList(TArrList&& other) : next(other.next), data(other.data), root(other.root),
size(other.size), capacity(other.capacity), free(other.free)
{
  other.next = nullptr;
  other.data = nullptr;
  other.root = -1;
  other.size = 0;
  other.capacity = 0;
  other.free = 0;
}

template <class T>
TArrList<T>::~TArrList()
{
  delete[] next;
  delete[] data;
}

template <class T>
int TArrList<T>::GetSize() const
{
  return size;
}

template <class T>
int TArrList<T>::GetCapacity() const
{
  return capacity;
}

template <class T>
int TArrList<T>::GetRoot() const
{
  return root;
}

template <class T>
int* TArrList<T>::GetNext() const
{
  return next;
}

template <class T>
T* TArrList<T>::GetData() const
{
  return data;
}

template <class T>
bool TArrList<T>::IsEmpty() const
{
  return size == 0;
}

template <class T>
bool TArrList<T>::IsFull() const
{
  return free == -1;
}

template <class T>
void TArrList<T>::Resize()
{
  int newCapacity = capacity * 2;
  int* newNext = new int[newCapacity];
  T* newData = new T[newCapacity];

  for (int i = 0; i < capacity; ++i)
  {
    newNext[i] = next[i];
    newData[i] = data[i];
  }

  for (int i = capacity; i < newCapacity - 1; ++i)
  {
    newNext[i] = i + 1;
  }
  newNext[newCapacity - 1] = -1;

  free = capacity;
  capacity = newCapacity;

  delete[] next;
  delete[] data;

  next = newNext;
  data = newData;
}

template <class T>
int TArrList<T>::AllocateNode()
{
  if (free == -1)
  {
    Resize();
  }

  int node = free;
  free = next[free];
  return node;
}

template <class T>
void TArrList<T>::FreeNode(int index)
{
  next[index] = free;
  free = index;
}

template <class T>
void TArrList<T>::PushFront(const T& value)
{
  int node = AllocateNode();
  data[node] = value;
  next[node] = root;
  root = node;
  size++;
}

template <class T>
void TArrList<T>::PushBack(const T& value)
{
  if (IsEmpty())
  {
    PushFront(value);
    return;
  }

  int node = AllocateNode();
  data[node] = value;
  next[node] = -1;

  int current = root;
  while (next[current] != -1)
  {
    current = next[current];
  }
  next[current] = node;
  size++;
}

template <class T>
T TArrList<T>::PopFront()
{
  if (IsEmpty())
  {
    throw("List is empty");
  }

  int node = root;
  T value = data[node];
  root = next[node];
  FreeNode(node);
  size--;

  return value;
}

template <class T>
T TArrList<T>::PopBack()
{
  if (IsEmpty())
  {
    throw("List is empty");
  }

  if (next[root] == -1)
  {
    return PopFront();
  }

  int current = root;
  int prev = -1;

  while (next[current] != -1)
  {
    prev = current;
    current = next[current];
  }

  T value = data[current];
  next[prev] = -1;
  FreeNode(current);
  size--;

  return value;
}

template <class T>
void TArrList<T>::InsertAfter(int index, const T& value)
{
  if (index == -1)
  {
    PushFront(value);
    return;
  }

  int node = AllocateNode();
  data[node] = value;
  next[node] = next[index];
  next[index] = node;
  size++;
}

template <class T>
void TArrList<T>::Remove(int index)
{
  if (IsEmpty() || index == -1)
  {
    return;
  }

  if (index == root)
  {
    PopFront();
    return;
  }

  int current = root;
  int prev = -1;

  while (current != -1 && current != index)
  {
    prev = current;
    current = next[current];
  }

  if (current == -1)
  {
    return;
  }

  next[prev] = next[current];
  FreeNode(current);
  size--;
}

template <class T>
TArrList<T>& TArrList<T>::operator=(const TArrList& other)
{
  if (this != &other)
  {
    delete[] next;
    delete[] data;

    capacity = other.capacity;
    size = 0;
    root = -1;
    free = 0;

    next = new int[capacity];
    data = new T[capacity];

    for (int i = 0; i < capacity - 1; ++i)
    {
      next[i] = i + 1;
    }
    next[capacity - 1] = -1;

    int current = other.root;
    while (current != -1)
    {
      PushBack(other.data[current]);
      current = other.next[current];
    }
  }
  return *this;
}

template <class T>
TArrList<T>& TArrList<T>::operator=(TArrList&& other)
{
  if (this != &other)
  {
    delete[] next;
    delete[] data;

    next = other.next;
    data = other.data;
    root = other.root;
    size = other.size;
    capacity = other.capacity;
    free = other.free;

    other.next = nullptr;
    other.data = nullptr;
    other.root = -1;
    other.size = 0;
    other.capacity = 0;
    other.free = 0;
  }
  return *this;
}

template <class T>
bool TArrList<T>::operator==(const TArrList& other) const
{
  if (size != other.size)
  {
    return false;
  }

  int current1 = root;
  int current2 = other.root;

  while (current1 != -1 && current2 != -1)
  {
    if (data[current1] != other.data[current2])
    {
      return false;
    }
    current1 = next[current1];
    current2 = other.next[current2];
  }

  return true;
}

template <class T>
bool TArrList<T>::operator!=(const TArrList& other) const
{
  return !(*this == other);
}

template <class T>
T& TArrList<T>::operator[](int index)
{
  if (index < 0 || index >= size)
  {
    throw("Index out of range");
  }

  int current = root;
  for (int i = 0; i < index; ++i)
  {
    current = next[current];
  }
  return data[current];
}

template <class T>
const T& TArrList<T>::operator[](int index) const
{
  if (index < 0 || index >= size)
  {
    throw("Index out of range");
  }

  int current = root;
  for (int i = 0; i < index; ++i)
  {
    current = next[current];
  }
  return data[current];
}

template <class T>
TArrList<T> TArrList<T>::operator+(const TArrList& other) const
{
  TArrList result(*this);
  int current = other.root;
  while (current != -1)
  {
    result.PushBack(other.data[current]);
    current = other.next[current];
  }
  return result;
}

template <class T>
int TArrList<T>::begin() const
{
  return root;
}

template <class T>
int TArrList<T>::end() const
{
  return -1;
}

template <class T>
int TArrList<T>::GetNextIndex(int current) const
{
  if (current == -1)
  {
    return -1;
  }
  return next[current];
}

template <class T>
int TArrList<T>::Count(const T& value) const
{
  int count = 0;
  int current = root;
  while (current != -1)
  {
    if (data[current] == value)
    {
      count++;
    }
    current = next[current];
  }
  return count;
}

template <class T>
TArrList<int> TArrList<T>::FindAll(const T& value) const
{
  TArrList<int> result;
  int current = root;
  while (current != -1)
  {
    if (data[current] == value)
    {
      result.PushBack(current);
    }
    current = next[current];
  }
  return result;
}

template <class T>
void TArrList<T>::SaveToFile(const std::string& filename) const
{
  std::ofstream file(filename, std::ios::binary);
  if (!file)
  {
    throw("Cannot open file for writing");
  }

  file.write(reinterpret_cast<const char*>(&size), sizeof(size));

  int current = root;
  while (current != -1)
  {
    file.write(reinterpret_cast<const char*>(&data[current]), sizeof(T));
    current = next[current];
  }
}

template <class T>
void TArrList<T>::LoadFromFile(const std::string& filename)
{
  std::ifstream file(filename, std::ios::binary);
  if (!file)
  {
    throw("Cannot open file for reading");
  }

  while (!IsEmpty())
  {
    PopFront();
  }

  int fileSize;
  file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));

  for (int i = 0; i < fileSize; ++i)
  {
    T value;
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
    PushBack(value);
  }
}

template <class T>
std::ostream& operator<<(std::ostream& os, const TArrList<T>& list)
{
  os << "[";
  int current = list.begin();
  while (current != list.end())
  {
    os << list[current];
    current = list.GetNextIndex(current);
    if (current != list.end())
    {
      os << ", ";
    }
  }
  os << "]";
  return os;
}

template <class T>
std::istream& operator>>(std::istream& is, TArrList<T>& list)
{
  while (!list.IsEmpty())
  {
    list.PopFront();
  }

  T value;
  while (is >> value)
  {
    list.PushBack(value);
    if (is.peek() == '\n')
      break;
  }
  return is;
}