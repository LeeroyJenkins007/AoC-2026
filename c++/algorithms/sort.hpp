#pragma once

#include <functional>
#include <iterator>

template <typename RandomIt, typename Compare>
void merge(RandomIt first, RandomIt mid, RandomIt last, Compare comp)
{
    using T = typename std::iterator_traits<RandomIt>::value_type;

    std::vector<T> temp;

    RandomIt left = first;
    RandomIt right = mid;

    //neither L or R are empty
    while(left != mid && right != last){
        if(comp(*left, *right)){
            temp.push_back(*left);
            ++left;
        }else{
            temp.push_back(*right);
            ++right;
        }
    }

    //R is empty
    while(left != mid){
        temp.push_back(*left);
        ++left;
    }

    //L is empty
    while(right != last){
        temp.push_back(*right);
        ++right;
    }

    std::move(temp.begin(), temp.end(), first);

};

template <typename RandomIt, typename Compare = std::less<>>
void mergeSort(RandomIt first, RandomIt last, Compare comp = {})
{

    auto size = last - first;
    if (size <= 1){
        return;
    }

    RandomIt mid = first + size / 2;

    mergeSort(first, mid, comp);
    mergeSort(mid, last, comp);

    merge(first, mid, last, comp);
};
