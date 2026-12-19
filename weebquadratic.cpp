#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <vector>
#include <iostream>
#include <cstdint>
#include <random>
#include <algorithm>
#include <string>
#include "stb_image_write.h"

//struct for img size
struct Size{
    int width,height;
};
// struct for background color and pixel buffor
struct Rgb{
    uint8_t red,green,blue;
};
struct Generate {
    // rng seed 
    std::mt19937 rng{std::random_device{}()};
    // generate random float for a,b
    std::uniform_real_distribution<float> coef{-1, 1};
    //generate random wallpaper number 
    std::uniform_int_distribution<int> id{1, 1000};
    // generate c (offset) for quadratic function 
    std::uniform_real_distribution<float> offset{0,1};
    // offset for fill (starts supper low just like me)
    std::uniform_real_distribution<float> offset_fll{0.8,1};
};
void quadricgen(
    int height,int width,std::vector<Rgb>& img, Generate& gen, Rgb color
)
{
    float a = gen.coef(gen.rng);
    float b = gen.coef(gen.rng);
    float c = gen.offset(gen.rng);
    // DRAWING THE QUADRATIC FUNCTIONNN CURVES(THEY BE CURVY LIKE WAIFU)
    float u;
    int prev = c*height;
    // loop for x columns
    for(int x = 0; x<width;x++){
        // f(u)
        u = x/static_cast<float>(width);
        // function value
        int y = (a*(u*u) + b*u + c)*height;
        // fix gaps between rows
        int hi = std::min(height - 1, std::max(prev, y));
        int lo = std::max(0, std::min(prev, y));
        prev = y;
        // set img vector at idx to color
        for(int g =lo;g<=hi;g++){
            //get img index
            int idx = x+g*width;
            img[idx] = color;
        }
    }

}
void quadricgen_fill(
    int height,int width,std::vector<Rgb>& img, Generate& gen, Rgb color
)
{
    float a = gen.coef(gen.rng);
    float b = gen.coef(gen.rng);
    float c = gen.offset_fll(gen.rng);
    // DRAWING THE QUADRATIC FUNCTIONNN CURVES(THEY BE CURVY LIKE WAIFU)
    float u;
    // loop for x columns
    for(int x = 0; x<width;x++){
        // f(u)
        u = x/static_cast<float>(width);
        // function value
        int y = (a*(u*u) + b*u + c)*height;
        int hi = height-1;
        int lo = std::max(0,y+1);
        // set img vector at idx to color
        for(int g =lo;g<=hi;g++){
            //get img index
            int idx = x+g*width;
            img[idx] = color;
        }
    }

}

int main(int argc, char *argv[]){
    Generate gen;
    Size size{1920,1080};
    Rgb bg{11,14,20};
    Rgb color{176,139,214};
    std::vector<Rgb> img((size.width*size.height),bg);
    std::string nameid = std::to_string(gen.id(gen.rng));
    std::string name = "wallpaper.png";

    bool fill = false;
    for(int i = 1; i < argc; i++){
        std::string arg = argv[i];
        if(arg == "fill") fill = true;
        else if(arg == "random") name = "wallpaper" + nameid + ".png";
        else name = arg;
    }
    for(int i =0;i<10;i++){
        if(fill) quadricgen_fill(size.height,size.width,img,gen,color);
        else quadricgen(size.height,size.width,img,gen,color);
    }
    stbi_write_png(name.c_str(),size.width, size.height,3,img.data(),sizeof(Rgb)*size.width);
    return 0;
}
