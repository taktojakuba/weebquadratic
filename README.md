# weebquadratic

Abstract wallpaper generator written in C++. Each run produces a new 1920×1080 image made of random quadratic curves.

![Example wallpaper](wallpaper582.png)
![Example wallpaper](wallpaper852.png)

## How it works

- Each curve is a quadratic function `y = a·u² + b·u + c`, where `u` is the horizontal position from 0 to 1. The coefficients are random, so every curve is different.
- The curve's height is scaled to the image height. For each column, the program fills every pixel between the previous column's row and the current one, so steep sections stay connected.
- The curves are drawn into a pixel buffer, 10 per wallpaper.
- The buffer is saved as `wallpaper.png` using [stb_image_write.h](https://github.com/nothings/stb).

## Build and run

Download the header into the project folder, then compile and run:

```bash
curl -O https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h
make
./weebquadratic
```

## Fun stats

- Each run is seeded from `std::random_device`, which allows up to 2^32 (about 4.3 billion) different wallpapers.
- Seeing every wallpaper at one per second would take about 136 years.
- Two runs match with a chance of about 1 in 4.3 billion.# weebquadratic
Abstract wallpaper generator writen in cpp
how does it work: 
generates quadratic functions based on height and width
draws them to pixel buffor
generates png using stb header
