#pragma once
#include <iostream>
#include <fstream>

template<typename T>
struct TListNode
{
  T data;
  TListNode* next;
  TListNode* prev;

  TListNode(const T& value);
};

template<typename T>
class TList
{
protected:
  size_t size;
  TListNode<T>* head;
  TListNode<T>* tail;

public:
  TList();
  TList(std::initializer_list<T> init);
  TList(const TList& oth);
  TList(TList&& oth);
  ~TList();

  size_t GetSize() const;
  TListNode<T>* GetHead() const;
  TListNode<T>* GetTail() const;

  bool IsEmpty() const;
  bool IsFull() const;
  void PushFront(const T& value);
  void PushBack(const T& value);
  T PopFront();
  T PopBack();
  void InsertAfter(TListNode<T>* node, const T& value);
  void Remove(TListNode<T>* node);
  void Clear();

  TList& operator=(const TList& oth);
  TList& operator=(TList&& oth);
  bool operator==(const TList& oth) const;
  bool operator!=(const TList& oth) const;
  T& operator[](size_t index);
  const T& operator[](size_t index) const;
  TList operator+(const TList& oth) const;

  size_t Count(const T& value) const;
  TList<TListNode<T>*> FindAll(const T& value) const;
  void SaveToFile(const std::string& filename) const;
  void LoadFromFile(const std::string& filename);

  TListNode<T>* begin();
  TListNode<T>* end();
  const TListNode<T>* begin() const;
  const TListNode<T>* end() const;


  template<typename T>
  friend std::ostream& operator<<(std::ostream& os, const TList<T>& list);

  template<typename T>
  friend std::istream& operator>>(std::istream& is, TList<T>& list);

};

template<typename T>
TListNode<T>::TListNode(const T& value) : data(value), next(nullptr), prev(nullptr)
{
}

template<typename T>
TList<T>::TList() : size(0), head(nullptr), tail(nullptr)
{
}

template<typename T>
TList<T>::TList(std::initializer_list<T> init) : size(0), head(nullptr), tail(nullptr)
{
  for (const auto& item : init)
  {
    PushBack(item);
  }
}

template<typename T>
TList<T>::TList(const TList& oth) : size(0), head(nullptr), tail(nullptr)
{
  TListNode<T>* current = oth.head;
  while (current != nullptr)
  {
    PushBack(current->data);
    current = current->next;
  }
}

template<typename T>
TList<T>::TList(TList&& oth) : size(oth.size), head(oth.head), tail(oth.tail)
{
  oth.size = 0;
  oth.head = nullptr;
  oth.tail = nullptr;
}

template<typename T>
TList<T>::~TList()
{
  Clear();
}

template<typename T>
size_t TList<T>::GetSize() const
{
  return size;
}

template<typename T>
TListNode<T>* TList<T>::GetHead() const
{
  return head;
}

template<typename T>
TListNode<T>* TList<T>::GetTail() const
{
  return tail;
}

template<typename T>
bool TList<T>::IsEmpty() const
{
  return size == 0;
}

template<typename T>
bool TList<T>::IsFull() const
{
  return false;
}

template<typename T>
void TList<T>::PushFront(const T& value)
{
  TListNode<T>* newNode = new TListNode<T>(value);

  if (IsEmpty())
  {
    head = tail = newNode;
  }
  else
  {
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
  }
  size++;
}

template<typename T>
void TList<T>::PushBack(const T& value)
{
  TListNode<T>* newNode = new TListNode<T>(value);

  if (IsEmpty())
  {
    head = tail = newNode;
  }
  else
  {
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
  }
  size++;
}

template<typename T>
T TList<T>::PopFront()
{
  if (IsEmpty())
  {
    throw("List is empty");
  }

  TListNode<T>* temp = head;
  T value = temp->data;

  if (head == tail)
  {
    head = tail = nullptr;
  }
  else
  {
    head = head->next;
    head->prev = nullptr;
  }

  delete temp;
  size--;
  return value;
}

template<typename T>
T TList<T>::PopBack()
{
  if (IsEmpty())
  {
    throw("List is empty");
  }

  TListNode<T>* temp = tail;
  T value = temp->data;

  if (head == tail)
  {
    head = tail = nullptr;
  }
  else
  {
    tail = tail->prev;
    tail->next = nullptr;
  }

  delete temp;
  size--;
  return value;
}

template<typename T>
void TList<T>::InsertAfter(TListNode<T>* node, const T& value)
{
  if (node == nullptr)
  {
    PushFront(value);
    return;
  }

  if (node == tail)
  {
    PushBack(value);
    return;
  }

  TListNode<T>* newNode = new TListNode<T>(value);
  newNode->next = node->next;
  newNode->prev = node;
  node->next->prev = newNode;
  node->next = newNode;
  size++;
}

template<typename T>
void TList<T>::Remove(TListNode<T>* node)
{
  if (node == nullptr)
    return;

  if (node == head)
  {
    PopFront();
    return;
  }

  if (node == tail)
  {
    PopBack();
    return;
  }

  node->prev->next = node->next;
  node->next->prev = node->prev;
  delete node;
  size--;
}

template<typename T>
void TList<T>::Clear()
{
  while (!IsEmpty())
  {
    PopFront();
  }
}


template<typename T>
TList<T>& TList<T>::operator=(const TList& oth)
{
  if (this != &oth)
  {
    Clear();
    TListNode<T>* current = oth.head;
    while (current != nullptr)
    {
      PushBack(current->data);
      current = current->next;
    }
  }
  return *this;
}

template<typename T>
TList<T>& TList<T>::operator=(TList&& oth)
{
  if (this != &oth)
  {
    Clear();
    size = oth.size;
    head = oth.head;
    tail = oth.tail;

    oth.size = 0;
    oth.head = nullptr;
    oth.tail = nullptr;
  }
  return *this;
}

template<typename T>
bool TList<T>::operator==(const TList& oth) const
{
  if (size != oth.size)
    return false;

  TListNode<T>* current1 = head;
  TListNode<T>* current2 = oth.head;

  while (current1 != nullptr && current2 != nullptr)
  {
    if (current1->data != current2->data)
      return false;
    current1 = current1->next;
    current2 = current2->next;
  }

  return true;
}

template<typename T>
bool TList<T>::operator!=(const TList& oth) const
{
  return !(*this == oth);
}

template<typename T>
T& TList<T>::operator[](size_t index)
{
  if (index >= size)
  {
    throw("Index out of range");
  }

  TListNode<T>* current = head;
  for (size_t i = 0; i < index; i++)
  {
    current = current->next;
  }
  return current->data;
}

template<typename T>
const T& TList<T>::operator[](size_t index) const
{
  if (index >= size)
  {
    throw("Index out of range");
  }

  TListNode<T>* current = head;
  for (size_t i = 0; i < index; i++)
  {
    current = current->next;
  }
  return current->data;
}

template<typename T>
TList<T> TList<T>::operator+(const TList& oth) const
{
  TList result(*this);
  TListNode<T>* current = oth.head;
  while (current != nullptr)
  {
    result.PushBack(current->data);
    current = current->next;
  }
  return result;
}

template<typename T>
size_t TList<T>::Count(const T& value) const
{
  size_t count = 0;
  TListNode<T>* current = head;
  while (current != nullptr)
  {
    if (current->data == value)
    {
      count++;
    }
    current = current->next;
  }
  return count;
}

template<typename T>
TList<TListNode<T>*> TList<T>::FindAll(const T& value) const
{
  TList<TListNode<T>*> result;
  TListNode<T>* current = head;
  while (current != nullptr)
  {
    if (current->data == value)
    {
      result.PushBack(current);
    }
    current = current->next;
  }
  return result;
}

template<typename T>
void TList<T>::SaveToFile(const std::string& filename) const
{
  std::ofstream file(filename, std::ios::binary);
  if (!file)
  {
    throw("Cannot open file for writing");
  }

  file.write(reinterpret_cast<const char*>(&size), sizeof(size));

  TListNode<T>* current = head;
  while (current != nullptr)
  {
    file.write(reinterpret_cast<const char*>(&current->data), sizeof(T));
    current = current->next;
  }
}

template<typename T>
void TList<T>::LoadFromFile(const std::string& filename)
{
  std::ifstream file(filename, std::ios::binary);
  if (!file)
  {
    throw("Cannot open file for reading");
  }

  Clear();

  size_t fileSize;
  file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));

  for (size_t i = 0; i < fileSize; i++)
  {
    T value;
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
    PushBack(value);
  }
}


template<typename T>
TListNode<T>* TList<T>::begin()
{
  return head;
}

template<typename T>
TListNode<T>* TList<T>::end()
{
  return nullptr;
}

template<typename T>
const TListNode<T>* TList<T>::begin() const
{
  return head;
}

template<typename T>
const TListNode<T>* TList<T>::end() const
{
  return nullptr;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const TList<T>& list)
{
  os << "[";
  const TListNode<T>* current = list.begin();
  while (current != list.end())
  {
    os << current->data;
    current = current->next;
    if (current != list.end())
    {
      os << ", ";
    }
  }
  os << "]";
  return os;
}

template<typename T>
std::istream& operator>>(std::istream& is, TList<T>& list)
{
  list.Clear();
  T value;
  while (is >> value)
  {
    list.PushBack(value);
    if (is.peek() == '\n')
      break;
  }
  return is;
}