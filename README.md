# NotDefteri

**BILB2001 · Yazılım Geliştirme I · Proje 1 · 2026–2027 Güz Yarıyılı**

C++20 ile yazılmış, konsolda çalışan bir not defteri uygulamasıdır. Öğrencileri kaydeder, ders tanımlarını ders kayıtları arasında paylaştırır, sınavları, ödevleri ve projeleri puanlar, ders istatistiklerini ve kredi ağırlıklı genel not ortalamasını (GANO) gösterir. Konsolda yönergedeki Türkçe etiketler kullanılır. Kaynak kod ve belgeler UTF-8 kodlamasındadır.

[Proje raporu](docs/rapor.pdf) · [UML sınıf diyagramı](docs/sinif-diyagrami.png)

## Ekip ve tanıtım videosu

Ekip üyelerinin adları ve üyelerin sesli anlatım yaptığı tanıtım videosunun bağlantısı henüz sağlanmadı. Raporda yapay zekâ desteğiyle yapılan çalışmalar belirtilmiştir. Nihai teslimde gerçek ekip üyelerinin adları, her üyenin kendi adıyla yaptığı anlamlı GitHub commit’leri ve her üyenin kodun bir bölümünü anlattığı 3–5 dakikalık bir video gereklidir.

## Derleme ve çalıştırma

`CMakeLists.txt` dosyasını içeren klasörü açın. CMake 3.20 veya daha yeni bir sürüm, Git ve C++20 destekleyen bir derleyici (GCC 11+, Clang 14+ veya Visual Studio 2022) kullanın. Projenin, derleyici araç zincirinin sağladıkları dışında üçüncü taraf çalışma zamanı kütüphanelerine bağımlılığı yoktur.

### macOS veya Linux · Bash ya da zsh

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama
```

Birden fazla yapılandırmayı destekleyen bir üreteç kullanıyorsanız derleme ve test sırasında Debug yapılandırmasını seçin. Ardından Debug dizinindeki yürütülebilir dosyayı çalıştırın.

### Windows · MSYS2 UCRT64 terminali

Eksik araçları **UCRT64** kabuğunda kurun.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

Proje kök dizininde Ninja’yı UCRT64 derleyicisiyle birlikte kullanın. Bu şekilde MinGW Makefiles için ayrıca bir derleme aracı kurmanız gerekmez.

```bash
cmake -S . -B build-ucrt -G Ninja -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ucrt
ctest --test-dir build-ucrt --output-on-failure
./build-ucrt/uygulama.exe
```

### Windows · VS Code PowerShell terminali

UCRT64 araçlarını kurduktan sonra VS Code’da projenin kök dizinini açın. Geçerli terminal oturumu için arama yolunu ayarlayın. İlk bulunan derleyicinin `C:\msys64\ucrt64\bin` altında olduğunu doğrulayın.

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
chcp.com 65001
Get-Command g++, cmake, ninja | Select-Object Name, Source
cmake -S . -B build-win -G Ninja "-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe" -DCMAKE_BUILD_TYPE=Debug
cmake --build build-win
ctest --test-dir build-win --output-on-failure
.\build-win\uygulama.exe
```

Üreteci veya derleyiciyi değiştirdiğinizde yeni bir derleme dizini seçin. Visual Studio 2022 zaten kuruluysa Developer PowerShell’de sırasıyla `cmake -S . -B build-vs -G "Visual Studio 17 2022"`, `cmake --build build-vs --config Debug`, `ctest --test-dir build-vs -C Debug --output-on-failure` ve `.\build-vs\Debug\uygulama.exe` komutlarını da kullanabilirsiniz. Doğrulama sırasında Visual Studio yöntemi denenmedi.

## Örnek verileri deneyin

Her değeri ayrı bir satıra girin.

```text
7
5
202612345
6
BILB2001
0
```

7. seçenek Ayşe Yılmaz, Ali Aksoy ve Elif Çelik’i ekler. BILB2001 beş, MATH1001 üç krediliktir. Ayşe’nin puanları sırasıyla 78, bir günlük gecikme sonrasında 80 ve 88’dir. Beklenen sonuç **82.4, BB ve GANO 3.00**’dır. BILB2001 dersinde ortalama 74.8, en yüksek not 94.0, en düşük not 48.0’dır. Örnek verilerdeki bir anahtar mevcut kayıtlarla çakışırsa hiçbir ekleme yapılmadan yükleme durdurulur.

| Seçim | İşlem | Girdi sırası |
| --- | --- | --- |
| 1 | Öğrenci ekle | Dokuz haneli numara, ad, soyad |
| 2 | Ders tanımla | Boşluk içermeyen kod, ders adı, pozitif tam sayı biçiminde kredi |
| 3 | Derse kaydet | Öğrenci numarası, ders kodu |
| 4 | Not gir | Numara, kod, tür, değerlendirme adı, yüzde cinsinden ağırlık ve ardından türe özgü puanlar |
| 5 | Karne göster | Öğrenci numarası |
| 6 | Ders raporu | Ders kodu |
| 7 | Örnek veri yükle | Başka girdi gerekmez |
| 0 | Çıkış | Dosya kipi etkinse verileri de kaydeder |

4. seçenekte sınavın ham puanı için 1’i, ödevin ham puanı ve ardından negatif olmayan gecikme günü sayısı için 2’yi, rapor ve ardından sunum puanı için 3’ü seçin. Ondalık ayırıcı olarak nokta kullanın. Puanlar sonlu ve 0–100 aralığında olmalıdır. Her ağırlık pozitif olmalıdır. Toplamın 100’ü aşmasına izin verilmez. Değerlendirmesi tamamlanmamış dersler için uyarı verilir. Bu dersler GANO’ya ve istatistiklere katılmaz. Kısa çizgi, tamamlanmış ders bulunmadığını gösterir.

### Ek puan özellikleri

**PowerShell**’de `.\build-win\uygulama.exe --extras` komutunu çalıştırın. **Bash**’te macOS/Linux derlemesinden sonra `./build/uygulama --extras`, MSYS2’de ise `./build-ucrt/uygulama.exe --extras` komutunu kullanın. Önce 7. seçenekle örnek verileri yükleyin. 8. seçenek öğrencileri eklenme sırasına göre gösterir.

| Madde | Erişim ve işleyiş |
| --- | --- |
| E1 | 9. seçeneğin ardından negatif olmayan bir N değeri girildiğinde maksimum öbekten GANO’su en yüksek ilk N öğrenci alınır. Eşitlikte numarası büyük olan önce gelir. |
| E2 | 10. seçenek ve ders kodu ile soyadı ağacında iç sıra gezinme yapılır. Eşitlikte önce ada, ardından numaraya bakılır. |
| E3 | Numarayla aramada öğrenci listesindeki kayıtlara işaret eden bir hash dizini kullanılır. |
| E4 | Menü, ortak istisna tabanı üzerinden geçersiz not, bulunamayan öğrenci ve ağırlık hatalarını yakalar. |
| E5 | 11. seçenek ve ders kodu ile ortalamaya göre sıralı liste, kalanlar listesi ve dokuz harf notunun histogramı gösterilir. |
| E6 | Kalıcı kayıt için `--file grades.ndb` ile başlatın. Dilerseniz `--extras` ile birlikte kullanın. |

### Kaydetme ve yeniden açma

**PowerShell**’de `.\build-win\uygulama.exe --file grades.ndb` veya **Bash**’te `./build/uygulama --file grades.ndb` komutunu çalıştırın. Önce 7’yi, ardından 0’ı seçin. Aynı klasörden aynı komutu yeniden çalıştırın, 5’i seçin ve 202612345 girin. Örnek verileri yeniden yüklemeniz gerekmez.

Varsayılan oturum yalnızca belleği kullanır. Dosya kipi, var olan etiketli UTF-8 dosyasını okur. Dosya yoksa boş başlar ve yalnızca 0 seçildiğinde kayıt yapar. Girdi sonuna ulaşıldığında kaydetmeden çıkar. Biçimi bozuk bir kayıt dosyası yüklemeyi durdurur. Aynı üst dizinde oluşturulan geçici dizin, yazma işlemi başarıyla tamamlanana kadar asıl dosyayı korur. Her dosyaya aynı anda yalnızca bir süreç yazmalıdır. Taşınabilirlik için basit bir ASCII dosya yolu seçin ve gerçek öğrenci verilerini Git’e eklemeyin.

### Notlandırma tercihleri

| Harf | AA | BA | BB | CB | CC | DC | DD | FD | FF |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Alt sınır | 90 | 85 | 80 | 75 | 70 | 65 | 60 | 50 | 0 |
| Not katsayısı | 4 | 3,5 | 3 | 2,5 | 2 | 1,5 | 1 | 0,5 | 0 |

Karşılaştırmalar, iki ondalık basamağa yuvarlanmış ortalama üzerinden yapılır. Katsayıların yarım puanlık aralıklarla belirlenmesi ve FD ile FF’nin başarısız sayılması projeye özgü tercihlerdir. Z1 ile yol haritasının 1. adımı, kurucuya verilen geçersiz girdilerin saklanmaması ve `gecerliMi()` işlevinin false döndürmesiyle bağdaştırılmıştır. Geçersiz öğrenciler listeye eklenemez.

## Doğrulama

CTest, `tum_testler` (test programında 60 kontrol) ve `menu` (önceden hazırlanmış altı terminal senaryosu) testlerini çalıştırır. Birim kontrolleri Release kipinde de etkindir. Sonuçları tek tek incelemek için Bash’te `./build/testler` veya PowerShell’de `.\build-win\testler.exe` komutunu çalıştırın. Her satırda kontrol kimliği, beklenen değer ve gerçek değer gösterilir.

GCC veya Clang ve ilgili tanılama araçlarının çalışma zamanı kütüphaneleri kuruluysa **Linux veya WSL Bash**’te ayrı bir tanılama derlemesi için şu komutları çalıştırın.

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
ctest --test-dir build-asan --output-on-failure
```

Raporda fiilen kullanılan araçlar, çalışma ortamının sınırlamaları ve YZ kullanım beyanı yer almaktadır.
