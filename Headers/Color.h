#ifndef MINILIB_COLOR_H
#define MINILIB_COLOR_H
#include <cstdint>
#include <string>
#include <sstream>

class Color {
    public:
    float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;

    Color(float r, float g, float b, float a = 1.0f);
    Color(int r, int g, int b, int a = 255);

    explicit Color(std::string hex);

    static Color FormRGB(int32_t rgb);
    static Color FromRGBA(uint32_t rgba);

    Color Lerp(const Color &target, float t) const;
    Color WithAlpha(float newAlpha) const;
    Color Invert() const;
    Color Lighten(float amount) const;
    Color Darken(float amount) const;

    std::string ToHex() const;
    uint32_t To32BitRGBA() const;
    uint32_t To32BitRGB() const;

    Color operator+(const Color &other) const;
    Color operator*(const Color &other) const;
    bool operator==(const Color &other) const;
    bool operator!=(const Color &other) const;
};



#endif //MINILIB_COLOR_H