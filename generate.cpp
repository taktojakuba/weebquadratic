#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <vector>
#include <iostream>
#include <cstdint>
#include <random>
#include <algorithm>
#include "stb_image_write.h"


int main(void){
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
    Rgb bg{10,10,10};
    //pixel buffor for im 
    std::vector<Rgb> img((size.width*size.height),bg);

    //quadratic function stuff f(u) = a*u^2 + b*u + c

    // declare generation model as rng(bc gamin and gamblin)
    std::mt19937 rng{std::random_device{}()};
    // generate a and b for quadratic function random floating point number from -1 to 1
    std::uniform_real_distribution<float> coef(-1, 1);
    // generate c (offset) for quadratic function 
    std::uniform_real_distribution<float> offset(0,1);
    // declare a,b,c
    float a = coef(rng);
    float b = coef(rng);
    float c = offset(rng);
    
    // DRAWING THE QUADRATIC FUNCTIONNN CURVES(THEY BE CURVY LIKE WAIFU)
    Rgb color{100,100,100};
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

    stbi_write_png("wallpaper.png",size.width, size.height,3,img.data(),sizeof(Rgb)*size.width);
    return 0;
}
