#include <gtest.h>
#include "..//build/Listlib/QueList.h"
#include "..//Listlib/StackList.h"

// Тесты для TStack
TEST(TStackTest, Constructors) {
  // Конструктор по умолчанию
  TStack<int> stack1;
  EXPECT_TRUE(stack1.IsEmpty());
  EXPECT_EQ(stack1.GetTop(), 0);

  // Конструктор с параметром (игнорируется)
  TStack<int> stack2(20);
  EXPECT_TRUE(stack2.IsEmpty());

  // Конструктор копирования
  TStack<int> stack3;
  stack3.Put(1);
  stack3.Put(2);
  TStack<int> stack4(stack3);
  EXPECT_EQ(stack4.GetTop(), 2);
  EXPECT_EQ(stack4.Get(), 2);
  EXPECT_EQ(stack4.Get(), 1);

  // Конструктор перемещения
  TStack<int> stack5(std::move(stack3));
  EXPECT_EQ(stack5.GetTop(), 2);
  EXPECT_TRUE(stack3.IsEmpty());
}

TEST(TStackTest, BasicOperations) {
  TStack<int> stack;

  // Put и Get
  stack.Put(10);
  stack.Put(20);
  stack.Put(30);

  EXPECT_FALSE(stack.IsEmpty());
  EXPECT_EQ(stack.GetTop(), 3);
  EXPECT_FALSE(stack.IsFull());

  EXPECT_EQ(stack.Get(), 30);
  EXPECT_EQ(stack.Get(), 20);
  EXPECT_EQ(stack.Get(), 10);
  EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStackTest, Operators) {
  TStack<int> stack1;
  stack1.Put(1);
  stack1.Put(2);
  stack1.Put(3);

  // Оператор присваивания копированием
  TStack<int> stack2;
  stack2 = stack1;
  EXPECT_EQ(stack2.GetTop(), 3);
  EXPECT_EQ(stack2.Get(), 3);
  EXPECT_EQ(stack2.Get(), 2);

  // Оператор присваивания перемещением
  TStack<int> stack3;
  stack3 = std::move(stack1);
  EXPECT_EQ(stack3.GetTop(), 3);
  EXPECT_TRUE(stack1.IsEmpty());

  // Операторы сравнения
  TStack<int> stack4;
  stack4.Put(1);
  stack4.Put(2);

  TStack<int> stack5;
  stack5.Put(1);
  stack5.Put(2);

  TStack<int> stack6;
  stack6.Put(3);
  stack6.Put(4);

  EXPECT_TRUE(stack4 == stack5);
  EXPECT_FALSE(stack4 == stack6);
  EXPECT_TRUE(stack4 != stack6);
  EXPECT_FALSE(stack4 != stack5);
}

TEST(TStackTest, Exceptions) {
  TStack<int> stack;

  // Get из пустого стека
  EXPECT_THROW(stack.Get(), const char*);

  // FindMin из пустого стека
  EXPECT_THROW(stack.FindMin(), const char*);
}

TEST(TStackTest, FindMin) {
  TStack<int> stack;
  stack.Put(5);
  stack.Put(2);
  stack.Put(8);
  stack.Put(1);
  stack.Put(4);

  EXPECT_EQ(stack.FindMin(), 1);

  // После извлечения минимальный элемент должен измениться
  stack.Get(); // Убираем 4
  stack.Get(); // Убираем 1
  EXPECT_EQ(stack.FindMin(), 2);
}


TEST(TStackTest, OutputOperator) {
  TStack<int> stack;
  stack.Put(1);
  stack.Put(2);
  stack.Put(3);

  std::stringstream ss;
  ss << stack;

  // Так как стек выводится сверху вниз
  EXPECT_EQ(ss.str(), "3 2 1 ");
}

// Тесты для TQueue
TEST(TQueueTest, Constructors) {
  // Конструктор по умолчанию
  TQueue<int> queue1;
  EXPECT_TRUE(queue1.IsEmpty());
  EXPECT_EQ(queue1.GetCount(), 0);

  // Конструктор с параметром (игнорируется)
  TQueue<int> queue2(15);
  EXPECT_TRUE(queue2.IsEmpty());

  // Конструктор копирования
  TQueue<int> queue3;
  queue3.Put(1);
  queue3.Put(2);
  TQueue<int> queue4(queue3);
  EXPECT_EQ(queue4.GetCount(), 2);
  EXPECT_EQ(queue4.Get(), 1);
  EXPECT_EQ(queue4.Get(), 2);

  // Конструктор перемещения
  TQueue<int> queue5(std::move(queue3));
  EXPECT_EQ(queue5.GetCount(), 2);
  EXPECT_TRUE(queue3.IsEmpty());
}

TEST(TQueueTest, BasicOperations) {
  TQueue<int> queue;

  // Put и Get (FIFO)
  queue.Put(10);
  queue.Put(20);
  queue.Put(30);

  EXPECT_FALSE(queue.IsEmpty());
  EXPECT_EQ(queue.GetCount(), 3);
  EXPECT_FALSE(queue.IsFull());

  // Проверка порядка FIFO
  EXPECT_EQ(queue.Get(), 10);
  EXPECT_EQ(queue.Get(), 20);
  EXPECT_EQ(queue.Get(), 30);
  EXPECT_TRUE(queue.IsEmpty());
}

TEST(TQueueTest, Operators) {
  TQueue<int> queue1;
  queue1.Put(1);
  queue1.Put(2);
  queue1.Put(3);

  // Оператор присваивания копированием
  TQueue<int> queue2;
  queue2 = queue1;
  EXPECT_EQ(queue2.GetCount(), 3);
  EXPECT_EQ(queue2.Get(), 1);
  EXPECT_EQ(queue2.Get(), 2);

  // Оператор присваивания перемещением
  TQueue<int> queue3;
  queue3 = std::move(queue1);
  EXPECT_EQ(queue3.GetCount(), 3);
  EXPECT_TRUE(queue1.IsEmpty());

  // Операторы сравнения
  TQueue<int> queue4;
  queue4.Put(1);
  queue4.Put(2);

  TQueue<int> queue5;
  queue5.Put(1);
  queue5.Put(2);

  TQueue<int> queue6;
  queue6.Put(3);
  queue6.Put(4);

  EXPECT_TRUE(queue4 == queue5);
  EXPECT_FALSE(queue4 == queue6);
  EXPECT_TRUE(queue4 != queue6);
  EXPECT_FALSE(queue4 != queue5);
}

TEST(TQueueTest, Exceptions) {
  TQueue<int> queue;

  // Get из пустой очереди
  EXPECT_THROW(queue.Get(), const char*);

  // FindMin из пустой очереди
  EXPECT_THROW(queue.FindMin(), const char*);
}

TEST(TQueueTest, FindMin) {
  TQueue<int> queue;
  queue.Put(5);
  queue.Put(2);
  queue.Put(8);
  queue.Put(1);
  queue.Put(4);

  EXPECT_EQ(queue.FindMin(), 1);

  // После извлечения минимальный элемент должен измениться
  queue.Get(); // Убираем 5
  EXPECT_EQ(queue.FindMin(), 1);
  queue.Get(); // Убираем 2
  queue.Get(); // Убираем 8
  EXPECT_EQ(queue.FindMin(), 1);
}

TEST(TQueueTest, FileOperations) {
  TQueue<int> original;
  original.Put(100);
  original.Put(200);
  original.Put(300);

  const std::string filename = "test_queue.bin";

  // Сохранение в файл
  EXPECT_NO_THROW(original.SaveToFile(filename));

  // Загрузка из файла
  TQueue<int> loaded;
  EXPECT_NO_THROW(loaded.LoadFromFile(filename));

  EXPECT_EQ(loaded.GetCount(), original.GetCount());
  EXPECT_EQ(loaded.Get(), 100);
  EXPECT_EQ(loaded.Get(), 200);
  EXPECT_EQ(loaded.Get(), 300);

  // Очистка
  remove(filename.c_str());
}

TEST(TQueueTest, OutputOperator) {
  TQueue<int> queue;
  queue.Put(1);
  queue.Put(2);
  queue.Put(3);

  std::stringstream ss;
  ss << queue;

  // Очередь выводится в порядке FIFO
  EXPECT_EQ(ss.str(), "1 2 3 ");
}

TEST(TQueueTest, ComplexOperations) {
  TQueue<int> queue;

  // Чередование операций
  queue.Put(1);
  queue.Put(2);
  EXPECT_EQ(queue.Get(), 1);
  queue.Put(3);
  queue.Put(4);
  EXPECT_EQ(queue.Get(), 2);
  EXPECT_EQ(queue.Get(), 3);
  queue.Put(5);
  EXPECT_EQ(queue.Get(), 4);
  EXPECT_EQ(queue.Get(), 5);
  EXPECT_TRUE(queue.IsEmpty());
}

TEST(TStackTest, ComplexOperations) {
  TStack<int> stack;

  // Чередование операций
  stack.Put(1);
  stack.Put(2);
  EXPECT_EQ(stack.Get(), 2);
  stack.Put(3);
  stack.Put(4);
  EXPECT_EQ(stack.Get(), 4);
  EXPECT_EQ(stack.Get(), 3);
  stack.Put(5);
  EXPECT_EQ(stack.Get(), 5);
  EXPECT_EQ(stack.Get(), 1);
  EXPECT_TRUE(stack.IsEmpty());
}

TEST(TQueueTest, LargeNumberOfElements) {
  TQueue<int> queue;
  const int NUM_ELEMENTS = 1000;

  for (int i = 0; i < NUM_ELEMENTS; ++i) {
    queue.Put(i);
  }

  EXPECT_EQ(queue.GetCount(), NUM_ELEMENTS);

  for (int i = 0; i < NUM_ELEMENTS; ++i) {
    EXPECT_EQ(queue.Get(), i);
  }

  EXPECT_TRUE(queue.IsEmpty());
}

TEST(TStackTest, LargeNumberOfElements) {
  TStack<int> stack;
  const int NUM_ELEMENTS = 1000;

  for (int i = 0; i < NUM_ELEMENTS; ++i) {
    stack.Put(i);
  }

  EXPECT_EQ(stack.GetTop(), NUM_ELEMENTS);

  for (int i = NUM_ELEMENTS - 1; i >= 0; --i) {
    EXPECT_EQ(stack.Get(), i);
  }

  EXPECT_TRUE(stack.IsEmpty());
}

// Тесты с разными типами данных
TEST(TStackTest, DifferentTypes) {
  TStack<std::string> stringStack;
  stringStack.Put("hello");
  stringStack.Put("world");
  EXPECT_EQ(stringStack.Get(), "world");
  EXPECT_EQ(stringStack.Get(), "hello");

  TStack<double> doubleStack;
  doubleStack.Put(3.14);
  doubleStack.Put(2.71);
  EXPECT_DOUBLE_EQ(doubleStack.Get(), 2.71);
  EXPECT_DOUBLE_EQ(doubleStack.Get(), 3.14);
}

TEST(TQueueTest, DifferentTypes) {
  TQueue<std::string> stringQueue;
  stringQueue.Put("hello");
  stringQueue.Put("world");
  EXPECT_EQ(stringQueue.Get(), "hello");
  EXPECT_EQ(stringQueue.Get(), "world");

  TQueue<double> doubleQueue;
  doubleQueue.Put(3.14);
  doubleQueue.Put(2.71);
  EXPECT_DOUBLE_EQ(doubleQueue.Get(), 3.14);
  EXPECT_DOUBLE_EQ(doubleQueue.Get(), 2.71);
}

