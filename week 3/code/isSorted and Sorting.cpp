#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;

// Check if the vector is sorted
bool isSorted(const vector<int>& values)
{
    for (int i = 0; i < values.size() - 1; i++)
    {
        if (values[i] > values[i + 1])
        {
            return false;
        }
    }

    return true;
}

// Bubble Sort
void bubbleSort(vector<int>& values)
{
    for (int i = 0; i < values.size() - 1; i++)
    {
        for (int j = 0; j < values.size() - i - 1; j++)
        {
            if (values[j] > values[j + 1])
            {
                int temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
}

// Selection Sort
void selectionSort(vector<int>& values)
{
    for (int i = 0; i < values.size() - 1; i++)
    {
        int smallest = i;

        for (int j = i + 1; j < values.size(); j++)
        {
            if (values[j] < values[smallest])
            {
                smallest = j;
            }
        }

        int temp = values[i];
        values[i] = values[smallest];
        values[smallest] = temp;
    }
}

// Insertion Sort
void insertionSort(vector<int>& values)
{
    for (int i = 1; i < values.size(); i++)
    {
        int key = values[i];
        int j = i - 1;

        while (j >= 0 && values[j] > key)
        {
            values[j + 1] = values[j];
            j--;
        }

        values[j + 1] = key;
    }
}

// Partition for Quick Sort
int partition(vector<int>& values, int low, int high)
{
    int pivot = values[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (values[j] < pivot)
        {
            i++;

            int temp = values[i];
            values[i] = values[j];
            values[j] = temp;
        }
    }

    int temp = values[i + 1];
    values[i + 1] = values[high];
    values[high] = temp;

    return i + 1;
}

// Quick Sort
void quickSort(vector<int>& values, int low, int high)
{
    if (low < high)
    {
        int pivot = partition(values, low, high);

        quickSort(values, low, pivot - 1);
        quickSort(values, pivot + 1, high);
    }
}

// Create random numbers
vector<int> randomArray(int size)
{
    vector<int> values;

    for (int i = 0; i < size; i++)
    {
        values.push_back(rand() % 100000);
    }

    return values;
}

// Create sorted numbers
vector<int> sortedArray(int size)
{
    vector<int> values;

    for (int i = 0; i < size; i++)
    {
        values.push_back(i);
    }

    return values;
}

// Create reverse sorted numbers
vector<int> reverseArray(int size)
{
    vector<int> values;

    for (int i = size; i > 0; i--)
    {
        values.push_back(i);
    }

    return values;
}

int main()
{
    srand(time(0));

    // Test the algorithms

    vector<int> test = {5, 2, 8, 1, 9, 3};

    vector<int> a = test;
    vector<int> b = test;
    vector<int> c = test;
    vector<int> d = test;

    bubbleSort(a);
    selectionSort(b);
    insertionSort(c);
    quickSort(d, 0, d.size() - 1);

    cout << "Testing the sorting algorithms:\n";

    cout << "Bubble Sort: ";
    cout << (isSorted(a) ? "PASS" : "FAIL") << endl;

    cout << "Selection Sort: ";
    cout << (isSorted(b) ? "PASS" : "FAIL") << endl;

    cout << "Insertion Sort: ";
    cout << (isSorted(c) ? "PASS" : "FAIL") << endl;

    cout << "Quick Sort: ";
    cout << (isSorted(d) ? "PASS" : "FAIL") << endl;

    // Benchmark

    int sizes[] = {1000, 5000, 10000};

    for (int size : sizes)
    {
        cout << "\n=============================\n";
        cout << "Size: " << size << endl;
        cout << "=============================\n";

        // Random input
        
        vector<int> random = randomArray(size);

        vector<int> temp;

        temp = random;
        auto start = chrono::high_resolution_clock::now();
        bubbleSort(temp);
        auto end = chrono::high_resolution_clock::now();

        cout << "Bubble Random: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = random;
        start = chrono::high_resolution_clock::now();
        selectionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Selection Random: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = random;
        start = chrono::high_resolution_clock::now();
        insertionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Insertion Random: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = random;
        start = chrono::high_resolution_clock::now();
        quickSort(temp, 0, temp.size() - 1);
        end = chrono::high_resolution_clock::now();

        cout << "Quick Random: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;

        // Already sorted input

        vector<int> sorted = sortedArray(size);

        temp = sorted;
        start = chrono::high_resolution_clock::now();
        bubbleSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Bubble Sorted: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = sorted;
        start = chrono::high_resolution_clock::now();
        selectionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Selection Sorted: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = sorted;
        start = chrono::high_resolution_clock::now();
        insertionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Insertion Sorted: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = sorted;
        start = chrono::high_resolution_clock::now();
        quickSort(temp, 0, temp.size() - 1);
        end = chrono::high_resolution_clock::now();

        cout << "Quick Sorted: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;

        // Reverse sorted input

        vector<int> reverse = reverseArray(size);

        temp = reverse;
        start = chrono::high_resolution_clock::now();
        bubbleSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Bubble Reverse: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = reverse;
        start = chrono::high_resolution_clock::now();
        selectionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Selection Reverse: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = reverse;
        start = chrono::high_resolution_clock::now();
        insertionSort(temp);
        end = chrono::high_resolution_clock::now();

        cout << "Insertion Reverse: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;


        temp = reverse;
        start = chrono::high_resolution_clock::now();
        quickSort(temp, 0, temp.size() - 1);
        end = chrono::high_resolution_clock::now();

        cout << "Quick Reverse: "
             << chrono::duration<double, milli>(end - start).count()
             << " ms" << endl;
    }

    return 0;
}