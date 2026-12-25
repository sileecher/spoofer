# Donanım bilgileri

Windows için C++17 ve Qt Widgets ile yazılmış salt okunur bir masaüstü uygulamasıdır. Açmak için `bin\HardwareInfo.exe` dosyasına çift tıklayın. Uygulamayı başka bir dizine taşırken DLL dosyaları ve `platforms` alt klasörüyle birlikte **bin klasörünün tamamını** kopyalayın.

![Örnek verilerle Qt arayüzü](docs/arayuz.png)

## Kullanım

- **Depolama ve ağ** bölümündeki listelerden sürücüyü ve fiziksel ağ kartını seçin. Birim seri numarası ve MAC adresi seçime göre değişir.
- **Yenile** düğmesi veya **F5** verileri arka planda okur. Hâlâ mevcut olan aygıtların seçimi korunur.
- Bir alanın yanındaki kopyalama düğmesini kullanabilir veya metni seçip **Ctrl+C** tuşlarına basabilirsiniz.
- **Gizle** bilgisayar adını, kimlikleri, seri numaralarını, ağ kartı adlarını ve MAC adresini ekranda maskeler. Bu alanların kopyalama düğmeleri **Göster** seçilene kadar gizli kalır. Daha önce panoya kopyalanmış bilgiler korunur.
- **—** işareti okunamayan alanları gösterir. Pencere daraltıldığında gruplar alt alta sıralanır.

Uygulama yönetici yetkisi istemez. Kimlikleri, kayıt defterini ve TPM yapılandırmasını değiştirmez. Sürücü yüklemez, donanım verilerini dosyaya kaydetmez ve uzak bir sunucuya göndermez.

## Okunan alanlar

| Alan | Kaynak |
| --- | --- |
| MachineGuid ve ProductId | Windows kayıt defteri |
| Bilgisayar adı | Windows'un etkin adı ve yeniden başlatma bekleyen ad |
| Anakart ve BIOS seri numaraları | `Win32_BaseBoard` ve `Win32_BIOS` |
| SMBIOS UUID ve işlemci kimliği | `Win32_ComputerSystemProduct` ve `Win32_Processor` |
| Fiziksel disk seri numarası | `Win32_DiskDrive` sorgusunun ilk kaydı |
| Birim seri numarası | Seçilen sürücünün `Win32_LogicalDisk` kaydı |
| MAC adresi | MAC ve GUID bildiren fiziksel `Win32_NetworkAdapter` kayıtları |
| TPM durumu ve sürümü | Windows TPM Base Services ve varsa WMI bilgisi |
| TPM üretici kodu, üretici sürümü ve durum bayrakları | `Win32_Tpm` |

Sürücü harfi seçimi yalnızca **birim seri numarasını** değiştirir. İlk fiziksel diskin seri numarası sabit kalır.

TPM sürümü için [Tbsi_GetDeviceInfo](https://learn.microsoft.com/en-us/windows/win32/api/tbs/nf-tbs-tbsi_getdeviceinfo) kullanılır. Etkinlik, aktivasyon ve sahiplik alanları [Win32_Tpm](https://learn.microsoft.com/en-us/windows/win32/secprov/win32-tpm) sorgusu sırasında alınan değerleri gösterir. Windows bu ayrıntıları her kullanıcıya sunmayabilir.

TPM algılanır ancak WMI üretici verilerini vermezse, uygulama varsa Windows'un önceden kaydettiği üretici kodunu ve sürümünü gösterir. Bu değerler güncel olmayabilir. Durum satırında **TPM üretici bilgileri önbellekten** uyarısı görünür. TPM anahtarları ve EK parmak izi okunmaz.

## Proje yapısı

Veri modüllerinin arayüzü `.h`, uygulaması `.cpp` dosyasındadır.

| Dosya | Sorumluluk |
| --- | --- |
| `src/WindowsInfo` | Windows kimlikleri ve bilgisayar adı |
| `src/Registry` | Metin ve sayı türündeki kayıtları salt okunur olarak alma |
| `src/Wmi` | Yerel COM bağlantısı, sorgular ve sonuç dönüşümleri |
| `src/HardwareInfo` | Bileşenler, birimler ve ağ kartları |
| `src/TpmInfo` | TPM bilgileri ve üretici kodunun çözümlenmesi |
| `src/Report` | Sonuçların birleştirilmesi ve varsayılan seçimler |
| `ui/Main.cpp` | Qt uygulamasının başlatılması |
| `ui/Window.h`, `ui/Window.cpp` | Pencere, arka planda okuma, seçimler ve kopyalama |
| `ui/Icons`, `ui/Theme.qss`, `ui/Theme.qrc` | Simgeler, renkler ve Qt kaynakları |
| `tests/` | Örnek veriler, yerel okuma ve pencere testleri |

## Kaynaktan derleme

Bu bilgisayarda **Derle.cmd** dosyasına çift tıklamak yeterlidir. Betik CMake ile derler, üç testi çalıştırır ve testler başarılıysa `bin` klasörünü günceller. Uygulama açıksa derlemeden önce kapatın.

| Araç | Konum |
| --- | --- |
| Qt 6.12.1 Widgets ve Concurrent | `D:\DevTools\Cpp\Qt\6.12.1\mingw_64` |
| MinGW 15.1 x64 | `D:\DevTools\Cpp\Qt\Tools\mingw1510_64` |
| CMake ve Ninja | `D:\DevTools\Cpp\CMake` ve `D:\DevTools\Cpp\Ninja` |

CMake önayarı Qt ile eşleşen MinGW derleyicisini seçer. Qt ve MinGW yolları yalnızca derleme sırasında kullanılır. Başka bir bilgisayarda yollar farklıysa `CMakePresets.json` ve `Derle.cmd` içindeki yolları güncelleyin.

PowerShell'den aynı adımları ayrı ayrı çalıştırmak için bu klasörde şu komutları kullanın.

```powershell
cmake --preset release
cmake --build --preset release
ctest --preset release
cmake --install build/qt-release --prefix .
```

Son komut [windeployqt](https://doc.qt.io/qt-6/windows-deployment.html) aracını kullanarak çalışma zamanı dosyalarını uygulamanın yanına kopyalar.

## Testler

- `report` örnek verilerle seçimleri ve biçimlendirmeyi sınar.
- `local_read` cihaz kimliklerini yazdırmadan yerel okuma sonucunu denetler. Donanım veya izinler nedeniyle bazı alanlar boş kalabilir.
- `qt_window` görünmeyen bir Qt penceresinde 17 alanı, seçimi, gizleme ve kopyalamayı, dar pencere düzenini ve arka planda yenilemeyi sınar. Önizleme yalnızca örnek verilerle hazırlanır.
