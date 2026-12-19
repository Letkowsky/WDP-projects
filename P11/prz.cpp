#include <stdio.h>
#include <vector>
#include <deque>

/*
Important observation:
We will want to find the largest number in a given interval,
and sometimes we want to move the beginning or the end by one to the right.
So we will store all the numbers in that interval in a sorted array, 
so we have access to the largest element in constant time. 
Now we want to extend the array by one to the right.
The new element has value v.
We want to add v to the sorted array, but that takes linear time.
We can ignore all the smaller elements than v in the array, 
because they will never worsen the result, when v is already in the interval.
Removing all the smaller elements than v in the array, also takes linear time, 
but now it is ammortized linear time, because we cannot remove more elements, 
than there added to the interval.

The same can be said and done for finding the smallest element. 

Additional comment:
there is no use in storing duplicates of elements, so they can be removed too.
*/

using namespace std;

int main(){
    int n,U;
    scanf("%d%d",&n,&U);

    vector<pair<int,int>> T;
    T.reserve(n);

    for(int i = 0 ; i < n ; ++i){
        int a,b;
        scanf("%d%d",&a,&b);
        T.push_back({a,b});
    }


    vector<pair<int,int>> UmaxIntervals;
    deque<int> MaxDQ = {T[0].second}, MinDQ = {T[0].second};

    int begin = 0;

    for(int end = 1 ; end < n ; ++end){
        // I want to add the T[end].second element 
        int endv = T[end].second;
        
        while(!MaxDQ.empty() && MaxDQ.front() <= endv) MaxDQ.pop_front();
        MaxDQ.push_front(endv);

        while(!MinDQ.empty() && MinDQ.front() >= endv) MinDQ.pop_front();
        MinDQ.push_front(endv);

        if(MaxDQ.back() - MinDQ.back() > U){
            UmaxIntervals.push_back({begin,end-1});

            while(MaxDQ.back() - MinDQ.back() > U){
                int begv = T[begin].second;

                if(MaxDQ.back() == begv) MaxDQ.pop_back();
                if(MinDQ.back() == begv) MinDQ.pop_back();
                begin++;
            }
        }
    }

    UmaxIntervals.push_back({begin,n-1}); // the last interval was omitted



    


    return 0;
}