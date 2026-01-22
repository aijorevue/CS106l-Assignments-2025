#ifndef CLASS_H
#define CLASS_H
#include<iostream>
#include<string>
template<typename T>
class Aijo{
    private:
        T aijo;
        void ai(){
            std::cout<<"Internal function triggered!" << std::endl;
        }
    public:
        Aijo():aijo(T{}){
            ai();
        }
        Aijo(T a):aijo(a){
            ai();
        }
        T get_data() const{
            return aijo;
        }
        void setter(T a){
            aijo=a;
        }
};
#endif