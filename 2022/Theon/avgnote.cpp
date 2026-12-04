#include <iostream>

int main(){

    //Analysis
    double ana = 6*0 + 9*1 + 9*1.7;
    //Maple
    double maple = 0;
    //c++
    double mapra = 3*0 + 4*1;
    //LA
    double la = 6*0 + 9*2.7;
    //Stocha
    double stocha = 6*1.3 + 6*1.7;
    //propädeutikum
    double propa = 0;
    //numa
    double numa = 6*3.0 + 6*3.3;
    //wahlpflicht
    double wahl = 9*2.3 + 9*1 + 6*1.3 + 6*1.3+9*2.3 + 3*0 + 6*1;
    //seminar
    double sem = 3*1;
    //informatik
    double info = 8*0 + 8*1 + 4*0 + 4*1 + 6*1.7;
    //bachelorarbeit
    double ba = 15*1 *1.5;


    int bestandenCP = (6 + 2*4 + 6 + 3 + 6) + (3) + (8+4);

    int gestricheneCP = 6 + 9 + 9 + 6;
    double gestricheneNoten = 6*3.3 + 9*2.7 + 9*2.3 + 6*1.7;

    double alleNoten = ana + maple + mapra + la + stocha + propa + numa + wahl + sem + info + ba;

    double baNote = (alleNoten - gestricheneNoten) / (187.5 - bestandenCP- gestricheneCP);

    std::cout << baNote;
    
}