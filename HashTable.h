#pragma once

#include <iostream>
using namespace std;

class HashTable
{
public:
  /* Constructor
  _m is the number of buckets.
  _fact is the factor required to divide the keys (alphabets) amongst the buckets. */
  HashTable(int _m, int _fact);

  /* Destructor/De-constructor */
  ~HashTable();

  /* Calculates an index using the key, and stores the value at index.*/
  void insert(char key, int value);

  /* Extends the HashTable when the LoadFactor increases a pre-defined margin.*/
  void extend();

  /* Returns a value stored at the provided key. If value doesn't exist, it returns -1. */
  int find(char key);

  /* Removes a value stored at the provided key. */
  void remove(char key);

  /* Calculated the LoadFactor of the HashTable. */
  double loadFactor();

private:
  /** HashTable array */
  int *buckets = 0;

  /** Size of array/number of buckets. */
  int m;

  /** Factor required to divide the buckets according to the keys (alphabets). */
  int fact;
};