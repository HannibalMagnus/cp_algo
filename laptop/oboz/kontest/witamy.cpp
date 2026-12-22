#include <iostream>

using namespace std;

int witam[16];

int main(){
    int t, n;
    cin>>t>>n;
    for(int i=0; i<t; i++){
        string s;
        cin.ignore();
        getline(cin, s);
        for(int j=0; j<s.size(); j++){
            if(s[j]=='w'){
                witam[0]++;
            }
            if(s[j]=='i'){
                witam[14]+=witam[13];
                witam[1]+=witam[0];
            }
            if(s[j]=='t'){
                witam[2]+=witam[1];
            }
            if(s[j]=='a'){
                witam[8]+=witam[7];
                witam[3]+=witam[2];
            }
            if(s[j]=='m'){
                witam[4]+=witam[3];
            }
            if(s[j]=='y'){
                witam[5]+=witam[4];
            }
            if(s[j]==' '){
                witam[9]+=witam[8];
                witam[6]+=witam[5];
            }
            if(s[j]=='n'){
                witam[7]+=witam[6];
            }
            if(s[j]=='o'){
                witam[12]+=witam[11];
                witam[10]+=witam[9];
            }
            if(s[j]=='b'){
                witam[11]+=witam[10];
            }
            if(s[j]=='z'){
                witam[13]+=witam[12];
            }
            if(s[j]=='i'){
            }
            if(s[j]=='e'){
                witam[15]+=witam[14];
            }
        }
        cout<<witam[15];
        for(int i=0; i<15; i++){
            witam[i]=0;
        }
    }
}