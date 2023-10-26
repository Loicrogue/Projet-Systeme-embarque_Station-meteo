#include "formater.hpp"

void formater(int *date_capteur,float* coordonnees, float* valeur,String *tab_final){
    
    for(int i = 0 ; i < 9 ; i++ ){
        if(i<6){
            tab_final[i] = (String) date_capteur[i];
        }
        else if(i <8){
            tab_final[i] = (String) coordonnees[i];
        }
        else{
            tab_final[i] = (String) valeur[i];
        }
    }
}
