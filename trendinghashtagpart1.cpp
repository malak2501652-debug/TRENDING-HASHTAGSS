#include "TrendingHashtags.h"

#include <QLabel>
#include <QTextEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QScrollArea>
#include <QWidget>

#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <cstdint>

using namespace std;

typedef pair<int, string> Item;


// Compare words by frequency
bool compare(Item a, Item b)
{
    if (a.first != b.first)
        return a.first > b.first;

    return a.second < b.second;
}


// Min Heap comparator
struct Compare
{
    bool operator()(Item a, Item b)
    {
        if (a.first != b.first)
            return a.first > b.first;

        return a.second < b.second;
    }
};


// Get Top K frequent words or hashtags
vector<Item> getTopK(unordered_map<string, int>& freq, int k)
{
    priority_queue<Item, vector<Item>, Compare> minHeap;

    // Go through all elements
    for (auto it = freq.begin(); it != freq.end(); it++)
    {
        minHeap.push({ it->second, it->first });

        // Keep only K elements
        if (minHeap.size() > k)
        {
            minHeap.pop();
        }
    }

    vector<Item> result;

    // Get elements from heap
    while (!minHeap.empty())
    {
        result.push_back(minHeap.top());
        minHeap.pop();
    }

    // Sort results
    sort(result.begin(), result.end(), compare);

    return result;
}
