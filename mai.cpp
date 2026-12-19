void quadricgen(int height,int width,std::vector<Rgb> img(width)){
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

