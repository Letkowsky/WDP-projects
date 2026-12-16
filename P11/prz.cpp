#include <stdio.h>
#include <vector>
#include <cmath>


double invSqrt(int x) {
    return 1.0 / std::sqrt(x);
}


int main(){
    int n,U;
    scanf("%d%d",&n,&U);

    std::vector<std::pair<int,int>> T;
    T.reserve(n);

    for(int i = 0 ; i < n ; ++i){
        int a,b;
        scanf("%d%d",&a,&b);
        T.push_back({a,b});
    }

    for(int begin = 0 ; begin < n ; ++begin){
        
    }

    


    return 0;
}