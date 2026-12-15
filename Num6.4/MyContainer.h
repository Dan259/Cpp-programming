#ifndef MYCONTAINER_H
#define MYCONTAINER_H

#include <iostream>
#include <vector>

using namespace std;

// maximum number of elements in the container
const int MAX_SIZE = 1000;

// The distance between two objects is found with the minus operator,
// so the type T must have operator- (for numbers it is the builtin one,
// for ships it is ShipData::operator-).
template <class T>
float getDiff(T a, T b)
{
    float d = a - b;
    if (d < 0)
        d = -d;
    return d;
}

// Container template with its own one direction iterator.
// The iterator starts at the first element and then always takes the
// nearest element that was not visited yet, so it builds a sequence
// of "nearest neighbours". The numbers of the passed elements are kept
// in the visited array of the container.
template <class T>
class MyContainer
{
public:
    // iterator of the container
    class iterator
    {
    public:
        iterator(T* items, int size, int* used, int cur)
        {
            data = items;
            count = size;
            visited = used;
            current = cur;
        }

        T& operator*()
        {
            return data[current];
        }

        // marks the current element as passed and moves
        // to the nearest element that is not passed yet
        iterator operator++()
        {
            visited[current] = 1;

            int next = -1;
            float best = 0;
            for (int i = 0; i < count; i++) {
                if (visited[i] == 1)
                    continue;
                float d = getDiff(data[current], data[i]);
                if (next == -1 || d < best) {
                    best = d;
                    next = i;
                }
            }
            current = next;   // -1 means that the end of the sequence is reached
            return *this;
        }

        bool operator!=(const iterator& other)
        {
            return current != other.current;
        }

    private:
        T* data;
        int count;
        int* visited;
        int current;
    };

    MyContainer()
    {
        count = 0;
        visited = new int[MAX_SIZE];
        for (int i = 0; i < MAX_SIZE; i++)
            visited[i] = 0;
    }

    ~MyContainer()
    {
        delete[] visited;
    }

    void add(T item)
    {
        items.push_back(item);
        count++;
    }

    void remove(int index)
    {
        for (int i = index; i < count - 1; i++) {
            items[i] = items[i + 1];
            visited[i] = visited[i + 1];
        }
        items.pop_back();
        visited[count - 1] = 0;
        count--;
    }

    // prints all elements of the container
    void info()
    {
        for (int i = 0; i < count; i++)
            cout << i << ": " << items[i] << endl;
    }

    int getSize()
    {
        return count;
    }

    iterator begin()
    {
        return iterator(&items[0], count, visited, 0);
    }

    iterator end()
    {
        return iterator(&items[0], count, visited, -1);
    }

private:
    vector<T> items;
    int* visited;
    int count;
};

#endif
