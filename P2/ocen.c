#include <stdio.h>
#include "gra.h"

static inline int gcd(int a , int b){
    if(a<b){
        int c = a;
        a = b;
        b = c;
    }

    while(b!=0){
        a%=b;

        int c = a;
        a = b;
        b = c;
    }

    return a;
}


int main(){
    int a,b;
    scanf("%d",&a);
    scanf("%d",&b);

    while(1){
        int nwd = 0;
        
        //ruch gracza 1

        int ruch_g1 = graj(a,b);
        
        switch(ruch_g1){
            case 0:
                printf("Gracz 1 przegrał\n");
                return 0;
            case 1:
                a--;

                nwd = gcd(a,b);
                a/=nwd;
                b/=nwd;
                break;
            case 2:
                b--;

                nwd = gcd(a,b);
                a/=nwd;
                b/=nwd;
        }
        printf("Po 1: %d " , a);
        printf("%d\n" ,b);

        //ruch gracza 2

        int ruch_g2 = graj(a,b);
        
        switch(ruch_g2){
            case 0:
                printf("Gracz 2 przegrał\n");
                return 0;
            case 1:
                a--;

                nwd = gcd(a,b);
                a/=nwd;
                b/=nwd;
                break;
            case 2:
                b--;

                nwd = gcd(a,b);
                a/=nwd;
                b/=nwd;
        }

        printf("Po 2: %d " , a);
        printf("%d\n" ,b);
    }



    return 0;
}