#pragma once
#include <iostream>
#include <fstream>
#include <algorithm>

template <class T>
class TStack
{
protected:
  struct TStackNode
  {
    T data;
    TStackNode* next;
    TStackNode(const T& value) : data(value), next(nullptr) {}
  };

  TStackNode* top;
  size_t size;

public:
  TStack();
  TStack(size_t initialCapacity); 
  TStack(const TStack& other);
  TStack(TStack&& other);
  ~TStack();

  size_t GetCapacity() const; 
  size_t GetTop() const;
  TStackNode* GetMemory() const; 

  void Put(const T& value);
  T Get();
  bool IsEmpty() const;
  bool IsFull() const;

  TStack& operator=(const TStack& other);
  TStack& operator=(TStack&& other);
  bool operator==(const TStack& other) const;
  bool operator!=(const TStack& other) const;

  template <class U>
  friend std::ostream& operator<<(std::ostream& os, const TStack<U>& stack);

  template <class U>
  friend std::istream& operator>>(std::istream& is, TStack<U>& stack);

  // допы
  void SaveToFile(const std::string& filename) const;
  void LoadFromFile(const std::string& filename);
  T FindMin() const;
};

template <class T>
TStack<T>::TStack() : top(nullptr), size(0)
{
}

template <class T>
TStack<T>::TStack(size_t initialCapacity) : top(nullptr), size(0)
{
}

template <class T>
TStack<T>::TStack(const TStack& other) : top(nullptr), size(0)
{
  if (!other.IsEmpty())
  {
    TStackNode* current = other.top;
    TStackNode* prev = nullptr;

    while (current != nullptr)
    {
      TStackNode* newNode = new TStackNode(current->data);

      if (prev == nullptr)
      {
        top = newNode;
      }
      else
      {
        prev->next = newNode;
      }

      prev = newNode;
      current = current->next;
      size++;
    }
  }
}

template <class T>
TStack<T>::TStack(TStack&& other) : top(other.top), size(other.size)
{
  other.top = nullptr;
  other.size = 0;
}

template <class T>
TStack<T>::~TStack()
{
  while (!IsEmpty())
  {
    Get();
  }
}

template <class T>
size_t TStack<T>::GetCapacity() const
{
  return size; 
}

template <class T>
size_t TStack<T>::GetTop() const
{
  return size;
}

template <class T>
typename TStack<T>::TStackNode* TStack<T>::GetMemory() const
{
  return top; 
}

template <class T>
void TStack<T>::Put(const T& value)
{
  TStackNode* newNode = new TStackNode(value);
  newNode->next = top;
  top = newNode;
  size++;
}

template <class T>
T TStack<T>::Get()
{
  if (IsEmpty())
  {
    throw ("Stack is empty");
  }

  TStackNode* temp = top;
  T value = temp->data;
  top = top->next;
  delete temp;
  size--;

  return value;
}

template <class T>
bool TStack<T>::IsEmpty() const
{
  return top == nullptr;
}

template <class T>
bool TStack<T>::IsFull() const
{
  return false; 
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& other)
{
  if (this != &other)
  {
    while (!IsEmpty())
    {
      Get();
    }

    if (!other.IsEmpty())
    {
      TStackNode* current = other.top;
      T* tempArray = new T[other.size];
      size_t index = 0;

      while (current != nullptr)
      {
        tempArray[index++] = current->data;
        current = current->next;
      }

      for (int i = index - 1; i >= 0; i--)
      {
        Put(tempArray[i]);
      }

      delete[] tempArray;
    }
  }
  return *this;
}

template <class T>
TStack<T>& TStack<T>::operator=(TStack&& other)
{
  if (this != &other)
  {
    while (!IsEmpty())
    {
      Get();
    }

    top = other.top;
    size = other.size;

    other.top = nullptr;
    other.size = 0;
  }
  return *this;
}

template <class T>
bool TStack<T>::operator==(const TStack& other) const
{
  if (size != other.size)
  {
    return false;
  }

  TStackNode* current1 = top;
  TStackNode* current2 = other.top;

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
bool TStack<T>::operator!=(const TStack& other) const
{
  return !(*this == other);
}

template <class T>
std::ostream& operator<<(std::ostream& os, const TStack<T>& stack)
{
  typename TStack<T>::TStackNode* current = stack.top;
  while (current != nullptr)
  {
    os << current->data << " ";
    current = current->next;
  }
  return os;
}

template <class T>
std::istream& operator>>(std::istream& is, TStack<T>& stack)
{
  size_t count;
  is >> count;
  for (size_t i = 0; i < count; ++i)
  {
    T value;
    is >> value;
    stack.Put(value);
  }
  return is;
}

template <class T>
void TStack<T>::SaveToFile(const std::string& filename) const
{
  std::ofstream file(filename, std::ios::binary);
  if (!file)
  {
    throw ("Cannot open file for writing");
  }

  file.write(reinterpret_cast<const char*>(&size), sizeof(size));

  T* tempArray = new T[size];
  TStackNode* current = top;
  for (int i = size - 1; i >= 0; i--)
  {
    tempArray[i] = current->data;
    current = current->next;
  }

  for (size_t i = 0; i < size; ++i)
  {
    file.write(reinterpret_cast<const char*>(&tempArray[i]), sizeof(T));
  }

  delete[] tempArray;
}

template <class T>
void TStack<T>::LoadFromFile(const std::string& filename)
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

  size_t fileSize;
  file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));

  T* tempArray = new T[fileSize];
  for (size_t i = 0; i < fileSize; ++i)
  {
    file.read(reinterpret_cast<char*>(&tempArray[i]), sizeof(T));
  }

  for (int i = fileSize - 1; i >= 0; i--)
  {
    Put(tempArray[i]);
  }

  delete[] tempArray;
}

template <class T>
T TStack<T>::FindMin() const
{
  if (IsEmpty())
  {
    throw ("Stack is empty");
  }

  T minElement = top->data;
  TStackNode* current = top->next;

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