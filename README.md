# Homework – Queues 

Assignment 2

CS 2420

Brad Peterson – Weber State University  

The goals of this assignment are to: 
 
• Help review C++. 

• To better understand classes, arrays, dynamic allocation and deallocation, error handling, templates, and 
basic logic.   
 
For my unit tests, I made a base class with methods that simply have enough logic to compile. You should not 
modify the base class.  Instead, you should modify the derived class and override the constructor, destructor, 
and all methods there (I gave you an example of overriding the constructor’s declaration).   
 
 
The QueueForCS2420 class needs the following members: 
 
Data members: 

• Four unsigned integer data members.  Their purposes are to store 1) the total capacity of the array, 2) the 
number of slots currently used in the queue (the size), 3) the head of the queue, and 4) the tail of the 
queue.  All can be initialized to zero.  Note on naming.  Data member #2 shouldn’t be named size, as 
the code has a method called size().  Also, data members #3 and #4 should not be named front and 
back, as methods must be named front() and back().  

• Note that arr is already defined in the base class, so you don’t need to define it in the derived class.  For 
most compilers, you must access it using this->arr instead of just arr. 

Constructors and methods: 

• A constructor -- This accepts an unsigned int capacity parameter.  The parameter should be copied into 
the appropriate data member.  The array must be allocated using the new keyword and the address stored 
in arr. 

• A destructor – Use the delete[]  keyword.   

• size() -- The return type is unsigned int.  Returns the number of used slots in the queue.  

• push_back() -- This method must have a single parameter.  The data type of that parameter is const T&.  
The push_back() method has a void return value.  This method should see if the queue is full.  If so, 
simply state an error message and return.  The method should also check if the tail index is out of 
bounds (past the bound of the array and the same as capacity), and if so, set this tail to zero. Otherwise, 
place the data in the array at the tail index.  Increment the tail index.  Increment the number of elements. 

• pop_front() -- This method does not have any parameter.  The return type is void.  The method first 
checks if the queue is empty.  If so, simply state an error message and return.  Otherwise, increment the 
head index.  If head index is too large (past the bounds of the array and the same as capacity), set it back 
to zero.  Decrement the number of elements.  

• front() and back() -- These two methods should check if the queue is empty.  If so, state an error 
message and throw an std::out_of_range error.  Otherwise, return the data at the head or the tail of the 
queue, respectively. (Remember, the tail index is always one past the actual item). 

• A copy constructor.  This accepts a const QueueForCS2420 object by reference.  Copy all four data 
members from the parameter object to the “this” object.  Allocate an array using the new keyword and 
store the address of the array in this’s arr.  Use a loop to iterate and copy items from the parameter’s arr 
into this’s arr. 

• A copy assignment operator overload.  This is like the copy constructor with some extra parts.  The copy 
assignment has as its return type const QueueForCS2420&.  The method must accept a QueueForCS2420 
object by reference.  First check that the “this” object and the parameter object aren’t the same (you 
don’t want to clone an object onto itself).  This first check can be done by comparing the address in this 
with the address of the parameter (use the address-of & to get the address of the parameter).   After 
confirming the addresses don’t match, then check if this’s arr address is nonzero, and if so, use delete[] 
to clear the array.  Next, copy all four data members from the parameter object to the “this” object.  
Allocate an array using the new keyword and store the address of the array in this’s arr.  Use a loop to 
iterate and copy items from the parameter’s arr into this’s arr.  At the end of this method, add the line: return *this; 
 
Use the .cpp file given.  Your assignment should pass all tests. Ensure that it also passes memory/valgrind tests 
in GitHub


== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)
