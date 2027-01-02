#include "Student.hpp"

#include <ostream>
#include <utility>

namespace okul {

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad) {
    // İlk adımda geçersiz bir geçici nesne sorgulanır. Reddedilen girdilerin hiçbirini saklama.
    if (no.size() == 9 && no.find_first_not_of("0123456789") == std::string::npos
        && ad.find_first_not_of(" \t\r\n\f\v") != std::string::npos) {
        no_ = std::move(no);
        ad_ = std::move(ad);
        soyad_ = std::move(soyad);
    }
}

bool Ogrenci::gecerliMi() const {
    return !no_.empty() && !ad_.empty();
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    os << o.ad_;
    if (!o.soyad_.empty()) {
        os << ' ' << o.soyad_;
    }
    return os << " (" << o.no_ << ')';
}

} // namespace okul
