#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef long double ld;
typedef long long ll;

typedef struct Cords{
    ld x;
    ld y;
} Cords;

typedef struct Rectangle{
    Cords bl; // bottom left point
    Cords tr; // top right poiny
} Rectangle;

typedef struct Circle{
    Cords center; // center of the Circle
    ld r; // radius
} Circle; 

typedef struct Fold{
    Cords f1; // the point of Fold one
    Cords f2; // the point of Fold two
} Fold;

typedef struct Sheet{
    char type; // either K , P or Z
    ll k; // index of the previous Sheet (from before the Fold) ; equal to -1 in case of P and K 

    union{
        Rectangle P;
        Circle K;
        Fold Z;
    } shape;

} Sheet;




const ld TOLERANCE = 1e-6L; // adjustable tolerance




// absolute value of a long double x
ld absol(const ld x){
    return x < 0 ? -x : x;
}

// squares the number
ld square(const ld x){ 
    return x * x; 
}

// reflects point p by a line marked by f1 and f2
Cords reflection(const Cords p, const Cords f1, const Cords f2){
    ld dx = f2.x - f1.x;
    ld dy = f2.y - f1.y;

    ld t = ((p.x - f1.x)*dx + (p.y - f1.y)*dy) / (square(dx) + square(dy));

    return (Cords){ 2*f1.x + 2*t*dx - p.x   ,   2*f1.y + 2*t*dy - p.y };
}

// determines on which side of f1 and f2 point p is located
// returns: { -1 if on the right ; 0 if on edge ; 1 if on the left }  
ll what_side(const Cords p, const Cords f1, const Cords f2){
    ld dx = f2.x - f1.x;
    ld dy = f2.y - f1.y;

    ld product = dx*(p.y - f1.y) - dy*(p.x - f1.x);
    
    if(absol(product) < TOLERANCE){
        return 0; // on edge
    }

    if(product > 0){
        return 1; // on the left
    }

    else{ // product < 0 
        return -1; // on the right
    }

}

// check if point p is inside the Circle c
bool inside_circle(const Circle c, const Cords p){
    if(square(p.x - c.center.x)  +  square(p.y - c.center.y)    <=    square(c.r)){
        return true;
    } 

    return false;

    // i know i could do:
    // return square(p.x - c.center.x)  +  square(p.y - c.center.y)    <=    square(c.r);
    // but imo it decrases readability
    // this comment applies to every next occurance of this code
}

// checks if poiny p is inside Rectangle r
bool inside_rectangle(const Rectangle r, const Cords p){
    if(r.bl.x <= p.x && p.x <= r.tr.x ){
        if(r.bl.y <= p.y && p.y <= r.tr.y){
            return true;
        }
    }

    return false;
}

ll spike_through(const Sheet* T, const ll i, const Cords p){
    if(T[i].type == 'P'){
        if(inside_rectangle(T[i].shape.P, p)){
            return 1;
        }
        return 0;
    }

    if(T[i].type == 'K'){
        if(inside_circle(T[i].shape.K, p)){
            return 1;
        }
        return 0;
    }

    // now i have a guarantee the the current shape type is 'Z' so a Fold

    ll on_what_side = what_side(p, T[i].shape.Z.f1, T[i].shape.Z.f2);

    if(on_what_side == -1){
        return 0;

        // my point p is on the right side of the Fold
        // but right side had been folded to the left side so there is nothing there
        // so the result is 0
    }

    if(on_what_side == 0){
        return spike_through(T, T[i].k, p);

        // my point p is excatly on the edge of the Fold
        // so i have to only check if the point went through the Sheet bofere the Fold
    }

    // now i have the guarantee that the current point p is on the left of the Fold

    return spike_through(T, T[i].k , p) + 
    spike_through(T, T[i].k , reflection(p, T[i].shape.Z.f1, T[i].shape.Z.f2));
    // i check if the point went through the Sheet before the relfection and if it went through it after 
}


int main(){
    ll n,q;
    scanf("%lld %lld", &n, &q);

    Sheet* T = malloc((size_t)n * sizeof(Sheet));

    if(T == NULL){ // memory allocation failed
        return 1;
    }

    for(ll i = 0 ; i < n ; ++i){
        char type;
        scanf(" %c", &type);
        
        T[i].type = type;
        

        if(type == 'P'){
            T[i].k = -1;

            ld x1,y1,x2,y2;
            scanf("%Lf %Lf %Lf %Lf", &x1, &y1, &x2, &y2);
            T[i].shape.P = (Rectangle) {(Cords){x1,y1},(Cords){x2,y2}};
        }

        if(type == 'K'){
            T[i].k = -1;

            ld x,y,r;
            scanf("%Lf %Lf %Lf", &x, &y, &r);
            T[i].shape.K = (Circle) {(Cords){x,y},r};
        }

        if(type == 'Z'){
            ll k;
            scanf("%lld", &k); k--;
            T[i].k = k;

            ld x1,y1,x2,y2;
            scanf("%Lf %Lf %Lf %Lf", &x1, &y1, &x2, &y2);
            T[i].shape.Z = (Fold) {(Cords){x1,y1},(Cords){x2,y2}};  
        }

    }

    // all data is loaded

    for(ll i = 0 ; i < q ; ++i){
        ll k;
        ld x,y;
        scanf("%lld %Lf %Lf", &k, &x, &y); k--;

        Cords p = (Cords){x,y};

        ll result = spike_through(T, k, p);
        printf("%lld\n",result);
    }


    free(T);
    return 0;
}