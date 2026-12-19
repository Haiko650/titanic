#include "ShipCore.h"
#include <iostream>
using namespace Atlantic;
static void emit(int i,const Position& eye,bool outside,bool bridge){
    for(int lean=0;lean<=1;lean++){
        for(int j=0;j<PartCount;j++){
            const auto v=Select(Parts[j],eye,outside,lean!=0,1.,false,bridge);
            if(v!=Level::None)std::cout<<i<<" "<<lean<<" "<<j<<" "<<(v==Level::Light?1:0)<<"\n";
        }
    }
}
int main(){
    for(int i=-1;i<PlaceCount;i++)emit(i,At(i),i<0,false);
    int id,deck;
    double x,z;
    while(std::cin>>id>>deck>>x>>z){
        if(deck<0||deck>8||id>=-1)return 1;
        const Position eye{deck,x,z,Heights[deck],0};
        Position standing;
        if(id!=-2&&!Floor(x,z,eye,standing)){
            std::cerr<<"unreachable viewer camera "<<id<<"\n";
            return 2;
        }
        emit(id,eye,id==-2,id==-2);
    }
}
