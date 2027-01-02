#include "SurnameKey.hpp"

#include <iterator>
#include <string_view>
#include <tuple>

namespace okul {
namespace {

// İşletim sisteminin yerel ayarlarına bağlı kalmadan büyük ve küçük harfi Türk alfabesinde aynı sıraya eşle.
std::string sortKey(std::string_view text) {
    constexpr std::string_view alphabet[] = {
        "Aa", "Bb", "Cc", "Çç", "Dd", "Ee", "Ff", "Gg", "Ğğ", "Hh", "Iı", "İi",
        "Jj", "Kk", "Ll", "Mm", "Nn", "Oo", "Öö", "Pp", "Qq", "Rr", "Ss", "Şş",
        "Tt", "Uu", "Üü", "Vv", "Ww", "Xx", "Yy", "Zz"
    };
    std::string key;
    while (!text.empty()) {
        std::size_t length = 1;
        while (length < text.size() && (static_cast<unsigned char>(text[length]) & 0xc0) == 0x80) {
            ++length;
        }
        const auto letter = text.substr(0, length);
        char rank = 1;
        for (const auto& pair : alphabet) {
            if (pair.find(letter) != std::string_view::npos) {
                break;
            }
            ++rank;
        }
        key += rank;
        if (rank > static_cast<int>(std::size(alphabet))) {
            key += letter;
        }
        text.remove_prefix(length);
    }
    return key;
}

} // namespace

SurnameKey::SurnameKey(const Ogrenci& student)
    : surname_(sortKey(student.soyad())), name_(sortKey(student.ad())), number_(student.no()) {}

bool operator<(const SurnameKey& a, const SurnameKey& b) {
    return std::tie(a.surname_, a.name_, a.number_) < std::tie(b.surname_, b.name_, b.number_);
}

} // namespace okul
