#include<iostream> 

// The lexer returns tokens [0-255] if it is an unknown character, otherwise one
// of these for known things.
enum Token {
    tok_eof = -1,           // End of File (or end of the input stream)

// commands
    tok_def = -2,           // keyword def, used to define functions
    tok_extern = -3,        // keyword extern, used to declare external functions (like standard C library functions) 

// primary
    tok_identifier = -4,    // variable or function name (such as x or foo)
    tok_number = -5,        // numeric literal (such as 1.0 or 42) 
};

static std::string IdentifierStr; // Filled in if tok_identifier
static double NumVal;             // Filled in if tok_number

static int getTok(){
    static int lastChar = ' '; 
    
    // skip all whitespace 
    while (isspace(lastChar)){
        lastChar = getchar(); 
    } 

    if(isalpha(lastChar)){ // identifier [a-zA-Z][a-zA-Z0-9]*
        while(isalnum(lastChar == getchar())){
            IdentifierStr += lastChar; 
        } 
        if (IdentifierStr == "def"){
            return tok_def; 
        }if(IdentifierStr == "extern"){
            return tok_extern; 
        }return tok_number; 
    }
    if (isdigit(lastChar) || lastChar == '.') {   // Number: [0-9.]+
        std::string NumStr;
        do {
            NumStr += lastChar;
            lastChar = getchar();
        } while (isdigit(lastChar) || lastChar == '.');

        NumVal = strtod(NumStr.c_str(), 0);
        return tok_number;
    }
}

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