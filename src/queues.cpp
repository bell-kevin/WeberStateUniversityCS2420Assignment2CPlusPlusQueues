// Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (Jan 2023)
#include <iostream>
#include <string>
#include <cstdio>
#include <vector>

using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;
using std::vector;

void pressAnyKeyToContinue();

// Helper vector to track destruction of Int objects
vector<bool> destructTracker;

// Custom class Int
class Int {
public:
  int val{ -1 };

  void operator=(const Int& objToClone) {
    if (this != &objToClone) {
      destructTracker[val] = true;
      this->val = objToClone.val;
    }
  }

  ~Int() {
    destructTracker[val] = true;
  }
};

// Custom class DestructorTester
class DestructorTester {
public:
  DestructorTester() {
    index.val = destructTracker.size();
    destructTracker.push_back(false);
  }

  ~DestructorTester() {
    destructTracker[index.val] = true;
  }

private:
  Int index;
};

// This base class helps the assignment compile and run without any changes.
// Do not modify it. You will instead override the methods in the derived classes below.
template <typename T>
class BaseQueue {
public:
  BaseQueue() {}

  void push_back(const T& item) {
    cout << "This push_back() method is filler, override it in the derived class" << endl;
  }

  void pop_front() {
    cout << "This pop_front() method is filler, override it in the derived class" << endl;
  }

  T front() {
    cout << "This front() method is filler, override it in the derived class" << endl;
    T temp{};
    return temp;
  }

  T back() {
    cout << "This back() method is filler, override it in the derived class" << endl;
    T temp{};
    return temp;
  }

  const unsigned int size() const {
    cout << "This size() method is filler, override it in the derived class" << endl;
    return 0;
  }

  // This just disables the copy/move constructors/assignments
  BaseQueue(const BaseQueue<T>& objToCopy) {
    cout << "This copy constructor is filler, override it in the derived class" << endl;
  }

  const BaseQueue<T>& operator=(const BaseQueue<T>& objToCopy) {
    cout << "This operator= is filler, override it in the derived class" << endl;
    return *this;
  };

  BaseQueue(BaseQueue<T>&& objToCopy) = delete;  // Disable link shortener
  BaseQueue<T>& operator=(BaseQueue<T>&& objToCopy) = delete;  // Disable link shortener

protected:
  T* arr{ nullptr };
};

//**********************************
//Write your code below here
//**********************************

// Derived class QueueForCS2420 from BaseQueue
template <typename T>
class QueueForCS2420 : public BaseQueue<T> {
private:
  unsigned int capacity;  // Total capacity of the array
  unsigned int usedSlots;  // Number of slots currently used in the queue (the size)
  unsigned int head;  // Head of the queue
  unsigned int tail;  // Tail of the queue

public:
  // Constructor
  QueueForCS2420(const unsigned int capacity)
      : capacity(capacity), usedSlots(0), head(0), tail(0) {
    this->arr = new T[capacity];
  }

  // Copy constructor
  QueueForCS2420(const QueueForCS2420<T>& objToCopy)
      : capacity(objToCopy.capacity), usedSlots(objToCopy.usedSlots), head(objToCopy.head), tail(objToCopy.tail) {
    this->arr = new T[capacity];
    for (unsigned int i = 0; i < capacity; i++) {
      this->arr[i] = objToCopy.arr[i];
    }
  }

  // Copy assignment operator
  const QueueForCS2420<T>& operator=(const QueueForCS2420<T>& objToCopy) {
    if (this == &objToCopy) {
      return *this;
    }

    if (this->arr != nullptr) {
      delete[] this->arr;
    }

    capacity = objToCopy.capacity;
    usedSlots = objToCopy.usedSlots;
    head = objToCopy.head;
    tail = objToCopy.tail;

    this->arr = new T[capacity];
    for (unsigned int i = 0; i < capacity; i++) {
      this->arr[i] = objToCopy.arr[i];
    }

    return *this;
  }

  // Destructor
  ~QueueForCS2420() {
    delete[] this->arr;
  }

  // Override push_back() method
  void push_back(const T& item) {
    if (usedSlots == capacity) {
      cout << "Error: Queue is full." << endl;
      return;
    }

    if (tail == capacity) {
      tail = 0;
    }

    this->arr[tail] = item;
    tail++;
    usedSlots++;
  }

  // Override pop_front() method
  void pop_front() {
    if (usedSlots == 0) {
      cout << "Error: Queue is empty." << endl;
      return;
    }

    head++;
    if (head == capacity) {
      head = 0;
    }

    usedSlots--;
  }

  // Override front() method
  T front() {
    if (usedSlots == 0) {
      throw std::out_of_range("Error: Queue is empty.");
    }

    return this->arr[head];
  }

  // Override back() method
  T back() {
    if (usedSlots == 0) {
      throw std::out_of_range("Error: Queue is empty.");
    }

    return this->arr[(tail + capacity - 1) % capacity];
  }

  // Override size() method
  const unsigned int size() const {
    return usedSlots;
  }
};

//**********************************
//Write your code above here
//**********************************

// This helps with testing, do not modify.
// This helps with testing, comment it in when ready, but do not modify the code.
bool checkTest(string testName, string whatItShouldBe, string whatItIs) {
  if (whatItShouldBe == whatItIs) {
    cout << "Passed " << testName << endl;
    return true;
  } else {
    if (whatItShouldBe == "") {
      cout << "***Failed test " << testName << " *** " << endl
           << "   Output was " << whatItIs << endl
           << "   Output should have been blank. " << endl;
    } else {
      cout << "***Failed test " << testName << " *** " << endl
           << "   Output was " << whatItIs << endl
           << "   Output should have been " << whatItShouldBe << endl;
    }
    exit(1);
    return false;
  }
}

template <typename T, typename U>
bool checkTest(string testName, T whatItShouldBe, U whatItIs) {
  if (whatItShouldBe == whatItIs) {
    cout << "Passed " << testName << endl;
    return true;
  } else {
    cout << "***Failed test " << testName << " *** " << endl
         << "   Output was " << whatItIs << endl
         << "   Output should have been " << whatItShouldBe << endl;
    return false;
    exit(1);
  }
}

// This helps with testing, do not modify.
bool checkTestMemory(string testName, int whatItShouldBe, int whatItIs) {
  if (whatItShouldBe == whatItIs) {
    cout << "Passed " << testName << endl;
    return true;
  } else {
    cout << "***Failed test " << testName << " *** " << endl
         << ".  ";
    cout << "You are manually managing " << whatItIs << " bytes in memory, but it should be " << whatItShouldBe << " bytes." << endl;
    return false;
    exit(1);
  }
}
