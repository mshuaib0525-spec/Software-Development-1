#pragma once

#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }

protected:
    static double checkedScore(double score);

private:
    std::string ad_;
    double agirlik_;
};

} // namespace okul
