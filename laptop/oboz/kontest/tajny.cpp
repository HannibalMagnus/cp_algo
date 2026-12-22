#include <iostream>

using namespace std;

int main(){
    int n;
    cin>>n;
    for(int i=0; i<n+1; i++){
        string input,output;
        getline(cin,input);
        for(int j=0; j<input.size(); j++){
            char s = input[j];
            if(s=='o'){
                output.push_back('a');
            }else if(s=='h'){
                output.push_back('b');
            }else if(s=='n'){
                output.push_back('c');
            }else if(s=='k'){
                output.push_back('d');
            }else if(s=='a'){
                output.push_back('e');
            }else if(s=='u'){
                output.push_back('f');
            }else if(s=='i'){
                output.push_back('g');
            }else if(s=='w'){
                output.push_back('h');
            }else if(s=='t'){
                output.push_back('i');
            }else if(s=='j'){
                output.push_back('j');
            }else if(s=='b'){
                output.push_back('k');
            }else if(s=='c'){
                output.push_back('l');
            }else if(s=='x'){
                output.push_back('m');
            }else if(s=='s'){
                output.push_back('n');
            }else if(s=='y'){
                output.push_back('o');
            }else if(s=='d'){
                output.push_back('p');
            }else if(s=='f'){
                output.push_back('q');
            }else if(s=='g'){
                output.push_back('r');
            }else if(s=='r'){
                output.push_back('s');
            }else if(s=='m'){
                output.push_back('t');
            }else if(s=='z'){
                output.push_back('u');
            }else if(s=='v'){
                output.push_back('v');
            }else if(s=='l'){
                output.push_back('w');
            }else if(s=='p'){
                output.push_back('x');
            }else if(s=='e'){
                output.push_back('y');
            }else if(s=='q'){
                output.push_back('z');
            }else if(s==' '){
                output.push_back(' ');
            }
        }
        cout<<output<<"\n";
    }
}