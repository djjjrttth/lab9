#include <iostream>
#include <vector>
#include <functional>
#include <map>
#include <string>
using namespace std;

struct KeyFunc{
    int operator()(double x){
        
        if (0 <= x && x <= 10) return 1;
        if (x > 10) return 2;
        return 0;
         
    }
};

struct ValueFunc{
    double operator()(double x){
        return x;
    }
};


template <typename key_func, typename T>
struct GroupInfo{
    key_func key;
    int count = 0;
    T minElem;
    T maxElem;
    double sum = 0;
    double avg = 0;
};

template <typename T, typename key_t, typename value_t>

auto groupStats(T* arr, int n, key_t keyFunc, value_t valueFunc){

    using key = decltype(keyFunc(arr[0]));
    


    vector<GroupInfo<key, T>> res;
    bool added;
    //ищем группу
    for (int i = 0; i < n; i++){
        added = false;
        for (int j = 0; j < res.size(); j++){
            //если нашли группу, то добавляем 
            if (res[j].key == keyFunc(arr[i])){
                added = true;
                res[j].count++;
                res[j].sum += valueFunc(arr[i]);
                res[j].avg = res[j].sum/res[j].count;
                if (valueFunc(res[j].minElem) > valueFunc(arr[i]))
                    res[j].minElem = arr[i];
                if (valueFunc(res[j].maxElem) < valueFunc(arr[i]))
                    res[j].maxElem = arr[i];

            }
            
        }
        // если не нашли группу, то создаем новую
        if (!added){
            GroupInfo<key, T> g;
            g.key = keyFunc(arr[i]);
            g.count = 1;
            g.sum = valueFunc(arr[i]);
            g.avg = g.sum/g.count;
            g.maxElem = arr[i];
            g.minElem = arr[i];

            res.push_back(g);
        }
    }


    return res;
}


int main(){


    int int_arr[] = {1, 2, 3, 4, 5, 11, 12, 13, 14, 21};

    auto key([](int x) { return x % 10; }); // лямбда
    auto value([](int x) -> int { return x; });

    cout << "Массив int" << endl;
    auto v_int = groupStats(int_arr, 10, key, value);
    for (int i = 0; i < v_int.size(); i++){
        cout << "key: " << v_int[i].key << endl;
        cout << "count: " << v_int[i].count << endl;
        cout << "minElem: " << v_int[i].minElem << endl;
        cout << "maxElem: " << v_int[i].maxElem << endl;
        cout << "sum: " << v_int[i].sum << endl;
        cout << "avg: " << v_int[i].avg << endl;
        cout << endl;
    }
    cout << endl;
    
    double double_arr[] = {1.1, -9.0, 0, 3.6, 10.12};
    KeyFunc k; // функторы
    ValueFunc v;
    auto v_double = groupStats(double_arr, 5, k, v);
    cout << "Массив double" << endl;
    for (int i = 0; i < v_double.size(); i++){
        cout << "key: " << v_double[i].key << endl;
        cout << "count: " << v_double[i].count << endl;
        cout << "minElem: " << v_double[i].minElem << endl;
        cout << "maxElem: " << v_double[i].maxElem << endl;
        cout << "sum: " << v_double[i].sum << endl;
        cout << "avg: " << v_double[i].avg << endl;
        cout << endl;
    }
    cout << endl;

    cout << "Массив string" << endl;

    string arrString[] = {"aaa", "bbb", "aaab", "bbbbbc", "c"};

    auto key_func = [](string s) { return s[0];};
    auto value_func = [](string s) { return s.length(); };

    auto v_str = groupStats(arrString, 5, key_func, value_func);
    for (int i = 0; i < v_str.size(); i++){
        cout << "key: " << v_str[i].key << endl;
        cout << "count: " << v_str[i].count << endl;
        cout << "minElem: " << v_str[i].minElem << endl;
        cout << "maxElem: " << v_str[i].maxElem << endl;
        cout << "sum: " << v_str[i].sum << endl;
        cout << "avg: " << v_str[i].avg << endl;
        cout << endl;
    }
    cout << endl;


}


