/* HashTable implementation. */
#include "hashtable.h"

/* Constructor */
HashTable::HashTable(int _m, int _fact)
{
  m = _m;       // m is the number of buckets
  fact = _fact; // fact is the factor required to divide the keys (alphabets) amongst the buckets

  buckets = new int[m](); // Initialising the buckets array with m number of buckets
}

/* Destructor/De-constructor */
HashTable::~HashTable()
{
  delete[] buckets;  // Deleting array
  buckets = nullptr; // Making sure it doesn't point anywhere

  m = 0; // 0 buckets
}

/* Calculates an index using the key, and stores the value at index.*/
void HashTable::insert(char key, int value)
{
  int index = int(key) % fact;
  buckets[index] = value;
}

/* Extends the HashTable when the LoadFactor increases a pre-defined margin.*/
void HashTable::extend()
{
  int oldSize = m;           // Previous size of the HashTable
  int *oldBuckets = buckets; // Pointing towards previous HashTable values

  m = m * 2;              // New size of hashtable will increase by 2
  buckets = new int[m](); // The array is initialised with twice as many buckets compared to the previous one

  for (int i = 0; i < oldSize; i++) // Inserting previous bucket values into the new buckets
  {
    if (oldBuckets[i] != 0)
    {
      insert(i, oldBuckets[i]);
    }
  }

  delete[] oldBuckets; // Deleting previous buckets' pointer
}

/* Returns a value stored at the provided key. If value doesn't exist, it returns -1. */
int HashTable::find(char key)
{
  int index = int(key) % fact; // Calculating index

  if (m > 0 && (buckets[index] != -1)) // Searching at that index value
  {
    return buckets[index];
  }
  return -1;
}

/* Removes a value stored at the provided key. */
void HashTable::remove(char key)
{
  int index = int(key) % fact; // Calculating index

  if (buckets[index] != -1) // If the value hasn't already been removed
  {
    buckets[index] = -1; // Value is removed
  }
}

/* Calculated the LoadFactor of the HashTable. */
double HashTable::loadFactor()
{
  int usedBuckets = 0;
  double loadfac = 0.0;

  for (unsigned int i = 0; i < m; i++) // m is the total number of buckets
  {
    if (buckets[i] != 0 && buckets[i] != -1) // Checking if each bucket contains a value, and counting, if true
    {
      usedBuckets += 1;
    }
  }

  loadfac = (usedBuckets / m);

  return loadfac;
}