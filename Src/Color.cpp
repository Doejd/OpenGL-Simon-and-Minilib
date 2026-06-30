#include "../Headers/Color.h"

template <typename T>
T clamp(T val, T min, T max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

Color::Color(float r, float g, float b, float a) {
    this->r = clamp(r, 0.0f, 1.0f);
    this->g = clamp(g, 0.0f, 1.0f);
    this->b = clamp(b, 0.0f, 1.0f);
    this->a = clamp(a, 0.0f, 1.0f);
}

Color::Color(int r, int g, int b, int a) {
    this->r = clamp(static_cast<float>(r) / 255.0f, 0.0f, 1.0f);
    this->g = clamp(static_cast<float>(g) / 255.0f, 0.0f, 1.0f);
    this->b = clamp(static_cast<float>(b) / 255.0f, 0.0f, 1.0f);
    this->a = clamp(static_cast<float>(a) / 255.0f, 0.0f, 1.0f);
}

Color::Color(std::string hex) {
    if (!hex.empty() && hex[0] == '#') hex = hex.substr(1);

    if (hex.size() != 6 || hex.size() != 8) throw std::invalid_argument("Invalid color string");

    uint rgbaValue;
    std::stringstream ss;
    ss << std::hex << hex;
    if (!(ss >> rgbaValue)) throw std::invalid_argument("Invalid hex numbers detected");

    if (hex.size() == 6) {
        this->r = static_cast<float>((rgbaValue >> 16) & 0xFF) / 255.0f;
        this->g = static_cast<float>((rgbaValue >> 8) & 0xFF) / 255.0f;
        this->b = static_cast<float>(rgbaValue & 0xFF) / 255.0f;
        this->a = 1.0f;
    }
    else {
        this->r = static_cast<float>((rgbaValue >> 24) & 0xFF) / 255.0f;
        this->g = static_cast<float>((rgbaValue >> 16) & 0xFF) / 255.0f;
        this->b = static_cast<float>((rgbaValue >> 8)  & 0xFF) / 255.0f;
        this->a = static_cast<float>(rgbaValue & 0xFF) / 255.0f;
    }
}

Color Color::FormRGB(int32_t rgb) {
    return {
        static_cast<float>((rgb >> 16) & 0xFF) / 255.0f, static_cast<float>((rgb >> 8) & 0xFF) / 255.0f,
        static_cast<float>(rgb & 0xFF) / 255.0f
    };
}

Color Color::FromRGBA(uint32_t rgba) {
    return {
        static_cast<float>((rgba >> 24) & 0xFF) / 255.0f, static_cast<float>((rgba >> 16) & 0xFF) / 255.0f,
        static_cast<float>((rgba >> 8) & 0xFF) / 255.0f, static_cast<float>(rgba & 0xFF) / 255.0f
    };
}

std::string Color::ToHex() const {
    std::string hex_nums = "0123456789ABCDEF";
    std::string result = "#";

    float channels[4] = {this->r, this->g, this->b, this->a};

    for (float &channel : channels) {
        if (channel < 0.0f) channel = 0.0f;
        if (channel > 1.0f) channel = 1.0f;

        int cur_color = static_cast<int>(channel * 255);

        int first_digit = cur_color / 16;
        int second_digit = cur_color % 16;

        result += hex_nums[first_digit];
        result += hex_nums[second_digit];
    }

    return result;
}

uint32_t Color::To32BitRGBA() const {
    return static_cast<int>(this->r * 255.0f) << 24 | static_cast<int>(this->g * 255.0f) << 16 |
        static_cast<int>(this->b * 255.0f) << 8 | static_cast<int>(this->a * 255.0f);
}

uint32_t Color::To32BitRGB() const {
    return static_cast<int>(this->r * 255.0f) << 16 | static_cast<int>(this->g * 255.0f) << 8 |
        static_cast<int>(this->b * 255.0f);
}

Color Color::Darken(float amount) const {
    return {clamp(this->r - amount, 0.0f, 1.0f), clamp(this->g - amount, 0.0f, 1.0f),
                 clamp(this->b - amount, 0.0f, 1.0f), this->a};
}

Color Color::Lighten(float amount) const {
    return {clamp(this->r + amount, 0.0f, 1.0f), clamp(this->g + amount, 0.0f, 1.0f),
                 clamp(this->b + amount, 0.0f, 1.0f), this->a};
}

Color Color::Invert() const {
    return {1.0f - this->r, 1.0f - this->g, 1.0f - this->b, this->a};
}

Color Color::Lerp(const Color &target, float t) const {
    float red = this->r * (1 - t) + target.r * t;
    float green = this->g * (1 - t) + target.g * t;
    float blue = this->b * (1 - t) + target.b * t;
    return {red, green, blue, target.a};
}

Color Color::WithAlpha(float newAlpha) const {
    return {this->r, this->g, this->b, clamp(newAlpha, 0.0f, 1.0f)};
}

Color Color::operator+(const Color &other) const {
    float red = clamp(this->r + other.r, 0.0f, 1.0f);
    float green = clamp(this->g + other.g, 0.0f, 1.0f);
    float blue = clamp(this->b + other.b, 0.0f, 1.0f);
    return {red, green, blue, this->a};
}

Color Color::operator*(const Color &other) const {
    float red = clamp(this->r * other.r, 0.0f, 1.0f);
    float green = clamp(this->g * other.g, 0.0f, 1.0f);
    float blue = clamp(this->b * other.b, 0.0f, 1.0f);
    return {red, green, blue, this->a};
}

bool Color::operator==(const Color &other) const {
    return this->r == other.r && this->g == other.g && this->b == other.b && this->a == other.a;
}

bool Color::operator!=(const Color &other) const {
    return !this->operator==(other);
}