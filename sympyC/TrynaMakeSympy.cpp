#include<iostream> 
#include<cmath> 
#include<vector> 
#include<string> 
#include<algorithm> 

using str = std::string;

// std::vector<char> symbolsInFunction(str symbols){
//     std::vector<char> c; 
//     for(auto& v: symbols){
//         if(v != ' ' && std::find(c.begin(), c.end(), v) == c.end()){
//             c.push_back(v); 
//         }
//     }
//     return c; 
// }

// float derivative(){
//     // lim h-> 0, (f(x + h) - f(x)) / h 
//     float h = 1e-5; 

// }

// // float newtonRaphson(str function, float ans = 0){
    
// // }

int fib(int x){
    if( x < 3 ){
        return 1; 
    }
    else{
        return fib(x-1)+fib(x-2);
    }
} 

int main(int argv, char** argc){ 

    int x; 

    std::cin >> x; 
    
    std::cout << fib(x); 

    return 0; 
}