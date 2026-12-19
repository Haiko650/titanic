#include "ShipCore.h"
#include <iostream>
using namespace Atlantic;
int main(){
    for(int i=-1;i<PlaceCount;i++)for(int lean=0;lean<=1;lean++){
        for(int j=0;j<PartCount;j++){
            const auto v=Select(Parts[j],At(i),i<0,lean!=0,1.);
            if(v!=Level::None)std::cout<<i<<" "<<lean<<" "<<j<<" "<<(v==Level::Light?1:0)<<"\n";
        }
    }
}
