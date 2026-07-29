#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <chrono>
#include <iomanip>

using namespace std;

int *mainDataArray = nullptr;
int currentDataSize = 0;

void generateRandomData();
void displayAllRecords();
void copyArray(int sourceArray[], int destinationArray[]);
void selectionSort(int numbersArray[]);
int partition(int numbersArray[], int startIndex, int endIndex);
void quickSort(int numbersArray[], int startIndex, int endIndex);
void merge(int numbersArray[], int leftIndex, int middleIndex, int rightIndex);
void mergeSort(int numbersArray[], int startIndex, int endIndex);
int binarySearch(int numbersArray[], int targetNumber);
int interpolationSearch(int numbersArray[], int targetNumber);
void displaySortMenu();
void displaySearchMenu();

int main()
{
    srand(time(0));

    cout << "==================================" << endl;
    cout << "    SYSTEM INITIALIZATION" << endl;
    cout << "==================================" << endl;
    while (true)
    {
        cout << "Enter the number of records to generate (minimum 100): ";

        if (!(cin >> currentDataSize))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid whole number." << endl;
            continue;
        }

        if (currentDataSize < 100)
        {
            cout << "The assignment requires a minimum of 100 records. Please try again." << endl;
        }
        else
        {
            break;
        }
    }

    mainDataArray = new int[currentDataSize];
    generateRandomData();

    int userChoice;

    while (true)
    {
        cout << "\n==================================" << endl;
        cout << "          MAIN MENU" << endl;
        cout << "==================================" << endl;
        cout << "1. Display All Records" << endl;
        cout << "2. Sort Records" << endl;
        cout << "3. Search for Number" << endl;
        cout << "4. Exit Application" << endl;
        cout << "==================================" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> userChoice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1 and 4." << endl;
            continue;
        }

        if (userChoice == 1)
        {
            displayAllRecords();
        }
        else if (userChoice == 2)
        {
            displaySortMenu();
        }
        else if (userChoice == 3)
        {
            displaySearchMenu();
        }
        else if (userChoice == 4)
        {
            cout << "\nCleaning up memory... Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid choice! Please enter 1, 2, 3, or 4." << endl;
        }
    }

    delete[] mainDataArray;
    return 0;
}

void generateRandomData()
{
    cout << "\nGenerating " << currentDataSize << " random numbers..." << endl;

    for (int currentIndex = 0; currentIndex < currentDataSize; currentIndex++)
    {
        mainDataArray[currentIndex] = rand() % 10000;
    }

    cout << "Done! Numbers have been successfully generated." << endl;
}

void displayAllRecords()
{
    cout << "\n--- ALL RECORDS ---" << endl;

    for (int currentIndex = 0; currentIndex < currentDataSize; currentIndex++)
    {
        cout << mainDataArray[currentIndex] << " ";

        if ((currentIndex + 1) % 20 == 0)
        {
            cout << endl;
        }
    }

    cout << endl;
}

void copyArray(int sourceArray[], int destinationArray[])
{
    for (int currentIndex = 0; currentIndex < currentDataSize; currentIndex++)
    {
        destinationArray[currentIndex] = sourceArray[currentIndex];
    }
}

void selectionSort(int numbersArray[])
{
    for (int currentIndex = 0; currentIndex < currentDataSize - 1; currentIndex++)
    {
        int indexOfSmallestNumber = currentIndex;

        for (int searchIndex = currentIndex + 1; searchIndex < currentDataSize; searchIndex++)
        {
            if (numbersArray[searchIndex] < numbersArray[indexOfSmallestNumber])
            {
                indexOfSmallestNumber = searchIndex;
            }
        }

        int temporaryVariable = numbersArray[currentIndex];
        numbersArray[currentIndex] = numbersArray[indexOfSmallestNumber];
        numbersArray[indexOfSmallestNumber] = temporaryVariable;
    }
}

int partition(int numbersArray[], int startIndex, int endIndex)
{
    int pivotValue = numbersArray[startIndex];
    int leftScanner = startIndex + 1;
    int rightScanner = endIndex;

    while (leftScanner <= rightScanner)
    {
        while (leftScanner <= endIndex && numbersArray[leftScanner] <= pivotValue)
        {
            leftScanner++;
        }
        while (rightScanner >= startIndex && numbersArray[rightScanner] > pivotValue)
        {
            rightScanner--;
        }
        if (leftScanner < rightScanner)
        {
            int temporaryVariable = numbersArray[leftScanner];
            numbersArray[leftScanner] = numbersArray[rightScanner];
            numbersArray[rightScanner] = temporaryVariable;
        }
    }

    numbersArray[startIndex] = numbersArray[rightScanner];
    numbersArray[rightScanner] = pivotValue;
    return rightScanner;
}

void quickSort(int numbersArray[], int startIndex, int endIndex)
{
    if (startIndex < endIndex)
    {
        int pivotIndex = partition(numbersArray, startIndex, endIndex);
        quickSort(numbersArray, startIndex, pivotIndex - 1);
        quickSort(numbersArray, pivotIndex + 1, endIndex);
    }
}

void merge(int numbersArray[], int leftIndex, int middleIndex, int rightIndex)
{
    int leftSize = middleIndex - leftIndex + 1;
    int rightSize = rightIndex - middleIndex;

    int *leftHalfArray = new int[leftSize];
    int *rightHalfArray = new int[rightSize];

    for (int index = 0; index < leftSize; index++)
    {
        leftHalfArray[index] = numbersArray[leftIndex + index];
    }
    for (int index = 0; index < rightSize; index++)
    {
        rightHalfArray[index] = numbersArray[middleIndex + 1 + index];
    }

    int leftArrayIndex = 0;
    int rightArrayIndex = 0;
    int mergedArrayIndex = leftIndex;

    while (leftArrayIndex < leftSize && rightArrayIndex < rightSize)
    {
        if (leftHalfArray[leftArrayIndex] <= rightHalfArray[rightArrayIndex])
        {
            numbersArray[mergedArrayIndex] = leftHalfArray[leftArrayIndex];
            leftArrayIndex++;
        }
        else
        {
            numbersArray[mergedArrayIndex] = rightHalfArray[rightArrayIndex];
            rightArrayIndex++;
        }
        mergedArrayIndex++;
    }

    while (leftArrayIndex < leftSize)
    {
        numbersArray[mergedArrayIndex] = leftHalfArray[leftArrayIndex];
        leftArrayIndex++;
        mergedArrayIndex++;
    }

    while (rightArrayIndex < rightSize)
    {
        numbersArray[mergedArrayIndex] = rightHalfArray[rightArrayIndex];
        rightArrayIndex++;
        mergedArrayIndex++;
    }

    delete[] leftHalfArray;
    delete[] rightHalfArray;
}

void mergeSort(int numbersArray[], int startIndex, int endIndex)
{
    if (startIndex < endIndex)
    {
        int middleIndex = (startIndex + endIndex) / 2;
        mergeSort(numbersArray, startIndex, middleIndex);
        mergeSort(numbersArray, middleIndex + 1, endIndex);
        merge(numbersArray, startIndex, middleIndex, endIndex);
    }
}

int binarySearch(int numbersArray[], int targetNumber)
{
    int leftBoundary = 0;
    int rightBoundary = currentDataSize - 1;

    while (leftBoundary <= rightBoundary)
    {
        int middleIndex = (leftBoundary + rightBoundary) / 2;

        if (numbersArray[middleIndex] == targetNumber)
        {
            return middleIndex;
        }
        else if (numbersArray[middleIndex] < targetNumber)
        {
            leftBoundary = middleIndex + 1;
        }
        else
        {
            rightBoundary = middleIndex - 1;
        }
    }
    return -1;
}

int interpolationSearch(int numbersArray[], int targetNumber)
{
    int leftBoundary = 0;
    int rightBoundary = currentDataSize - 1;

    while (leftBoundary <= rightBoundary && targetNumber >= numbersArray[leftBoundary] && targetNumber <= numbersArray[rightBoundary])
    {

        if (leftBoundary == rightBoundary)
        {
            if (numbersArray[leftBoundary] == targetNumber)
            {
                return leftBoundary;
            }
            return -1;
        }

        if (numbersArray[rightBoundary] == numbersArray[leftBoundary])
        {
            if (numbersArray[leftBoundary] == targetNumber)
            {
                return leftBoundary;
            }
            return -1;
        }

        int guessedPosition = leftBoundary + ((targetNumber - numbersArray[leftBoundary]) * (rightBoundary - leftBoundary) / (numbersArray[rightBoundary] - numbersArray[leftBoundary]));

        if (guessedPosition < leftBoundary || guessedPosition > rightBoundary)
        {
            return -1;
        }

        if (numbersArray[guessedPosition] == targetNumber)
        {
            return guessedPosition;
        }
        else if (numbersArray[guessedPosition] < targetNumber)
        {
            leftBoundary = guessedPosition + 1;
        }
        else
        {
            rightBoundary = guessedPosition - 1;
        }
    }

    return -1;
}

void displaySortMenu()
{
    int sortingChoice;

    cout << "\n--- SORTING MENU ---" << endl;
    cout << "1. Selection Sort" << endl;
    cout << "2. Quick Sort" << endl;
    cout << "3. Merge Sort" << endl;
    cout << "Enter your choice: ";

    if (!(cin >> sortingChoice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Returning to Main Menu..." << endl;
        return;
    }

    int *temporaryArray = new int[currentDataSize];
    copyArray(mainDataArray, temporaryArray);

    auto startTime = chrono::high_resolution_clock::now();

    if (sortingChoice == 1)
    {
        cout << "\nRunning Selection Sort..." << endl;
        selectionSort(temporaryArray);
    }
    else if (sortingChoice == 2)
    {
        cout << "\nRunning Quick Sort..." << endl;
        quickSort(temporaryArray, 0, currentDataSize - 1);
    }
    else if (sortingChoice == 3)
    {
        cout << "\nRunning Merge Sort..." << endl;
        mergeSort(temporaryArray, 0, currentDataSize - 1);
    }
    else
    {
        cout << "Invalid choice! Returning to Main Menu..." << endl;
        delete[] temporaryArray;
        return;
    }

    auto endTime = chrono::high_resolution_clock::now();

    long long timeTakenNano = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
    double timeTakenMilli = timeTakenNano / 1000000.0;

    cout << "\n--- SORTED ARRAY ---" << endl;
    for (int currentIndex = 0; currentIndex < currentDataSize; currentIndex++)
    {
        cout << temporaryArray[currentIndex] << " ";
        if ((currentIndex + 1) % 20 == 0)
        {
            cout << endl;
        }
    }
    cout << endl;

    // Time taken is now printed AFTER the array
    cout << "\nSorting complete!" << endl;
    cout << "=======================================" << endl;
    cout << fixed << setprecision(4);
    cout << "TIME TAKEN: " << timeTakenMilli << " milliseconds (ms)" << endl;
    cout << "=======================================" << endl;

    delete[] temporaryArray;
}

void displaySearchMenu()
{
    int targetNumber;

    cout << "\nEnter a number to search for: ";
    if (!(cin >> targetNumber))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Returning to Main Menu..." << endl;
        return;
    }

    int *searchArray = new int[currentDataSize];
    copyArray(mainDataArray, searchArray);

    cout << "Preparing data... (Sorting using Quick Sort behind the scenes)" << endl;
    quickSort(searchArray, 0, currentDataSize - 1);

    int searchChoice;
    cout << "\n--- SEARCHING MENU ---" << endl;
    cout << "1. Binary Search" << endl;
    cout << "2. Interpolation Search" << endl;
    cout << "Enter your choice: ";

    if (!(cin >> searchChoice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Returning to Main Menu..." << endl;
        delete[] searchArray;
        return;
    }

    int resultLocation = -1;

    auto startTime = chrono::high_resolution_clock::now();

    if (searchChoice == 1)
    {
        cout << "\nRunning Binary Search..." << endl;
        resultLocation = binarySearch(searchArray, targetNumber);
    }
    else if (searchChoice == 2)
    {
        cout << "\nRunning Interpolation Search..." << endl;
        resultLocation = interpolationSearch(searchArray, targetNumber);
    }
    else
    {
        cout << "Invalid choice! Returning to Main Menu..." << endl;
        delete[] searchArray;
        return;
    }

    auto endTime = chrono::high_resolution_clock::now();

    long long timeTakenNano = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
    double timeTakenMicro = timeTakenNano / 1000.0;
    double timeTakenMilli = timeTakenNano / 1000000.0;

    if (resultLocation != -1)
    {
        cout << "SUCCESS: The number " << targetNumber << " was found at position " << resultLocation << " in the sorted array!" << endl;
    }
    else
    {
        cout << "FAILED: The number " << targetNumber << " is NOT in the array!" << endl;
    }

    cout << "=======================================" << endl;
    cout << fixed << setprecision(4);
    cout << "TIME TAKEN: " << timeTakenMilli << " milliseconds (ms) / " << timeTakenMicro << " microseconds (us)" << endl;
    cout << "=======================================" << endl;

    delete[] searchArray;
}