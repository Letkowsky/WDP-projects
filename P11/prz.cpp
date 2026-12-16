#include <stdio.h>
#include <vector>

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

    


    return 0;
}