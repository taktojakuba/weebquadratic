#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <vector>
#include <iostream>
#include <cstdint>
#include <random>
#include <algorithm>
#include <string>
#include "stb_image_write.h"


int main(int argc, char *argv[]){
    //struct for img size
    struct Size{
        int width,height;
    };
    // struct for background color and pixel buffor
    struct Rgb{
        uint8_t red,green,blue;
    };
    // window size 
    Size size{1920,1080};
    // background color default color of pixel for pixel buffor
    Rgb bg{11,14,20};
    //pixel buffor for im 
    std::vector<Rgb> img((size.width*size.height),bg);

    //quadratic function stuff f(u) = a*u^2 + b*u + c

    // declare generation model as rng(bc gamin and gamblin)
    std::mt19937 rng{std::random_device{}()};
    // generate a and b for quadratic function random floating point number from -1 to 1
    std::uniform_real_distribution<float> coef(-1, 1);
    //generate random wallpaper number 
    std::uniform_int_distribution<int> id(1, 1000);
    // generate c (offset) for quadratic function 
    std::uniform_real_distribution<float> offset(0,1);
    for(int i =0;i<10;i++){
    // declare a,b,c
    float a = coef(rng);
    float b = coef(rng);
    float c = offset(rng);
    
    // DRAWING THE QUADRATIC FUNCTIONNN CURVES(THEY BE CURVY LIKE WAIFU)
    Rgb color{176,139,214};
    float u;
    int prev = c*size.height;
    // loop for x columns
    for(int x = 0; x<size.width;x++){
        // f(u)
        u = x/static_cast<float>(size.width);
        // function value
        int y = (a*(u*u) + b*u + c)*size.height;
        // fix gaps between rows
        int hi = std::min(size.height - 1, std::max(prev, y));
        int lo = std::max(0, std::min(prev, y));
        prev = y;
        // set img vector at idx to color
        for(int g =lo;g<=hi;g++){
            //get img index
            int idx = x+g*size.width;
            img[idx] = color;
        }
    }
    }
    std::string nameid = std::to_string(id(rng));
    std::string name;
    if(argc>1){
        if(std::string(argv[1])=="random"){
            name = "wallpaper"+nameid+".png";
            stbi_write_png(name.c_str(),size.width, size.height,3,img.data(),sizeof(Rgb)*size.width);
        }
        else{
            name = std::string(argv[1]);
            stbi_write_png(name.c_str(),size.width, size.height,3,img.data(),sizeof(Rgb)*size.width);
        }
    }
    else{
        name = "wallpaper.png";
        stbi_write_png(name.c_str(),size.width, size.height,3,img.data(),sizeof(Rgb)*size.width);
    }
    return 0;
}
