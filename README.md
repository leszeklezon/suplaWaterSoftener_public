**Kontorla Zmiękczacza wody**

Kodowanie w VSCODE z zainstalowanym PlatformIo.
Oparcie się o ekosystem SUPLA

- użyta płytka WEMOS R1 mini 1.0
- laserowy sensor odległości -> VL53L0X
- konverter napięć z 12V na 5V

- **Podłączenia**

  **_WEMOS_**

  - PIN wyjściowy -> GPIO2 -> D4 -> poprzez rezystor 300 Ohm do diody LED i masy
  - PIN D1 i D2 odpowiednio jako SCL , SDA podpięte do tak opisanych pinów czujnika odległości
  - PIN D6 jako wejście od guzika CONFIG do masy

  **_Czujnik zbliżeniowy VL53L0X podłączenia:_**

  - VCC - 5V 
  - GND -> do masa
  - SCL -> D1 mikroprocesora
  - SDA -> D2 mikroprocesora

  **_Czujnik zbliżeniowy VL53L0X podłączenia:_**

  - VCC - 5V 
  - GND -> do masa
  - SCL -> D1 mikroprocesora
  - SDA -> D2 mikroprocesora
  

Załączony plik schematu można obejrzeć (assets/WIFI_waterSoftener_falstad_com.txt) w https://falstad.com
Na schemacie na dziś nadmiarowo przepuszczenie masy z czujnika przez tranzystor celem resetowania 
ta wersja nie jest wdrożona - kod zaremowany 

**Instalacja urządzenia w SUPLA**

- Urządzenie na potrzeby auto instalacji w SUPLA wystawia sieć o SID: SUPLA-AAFF
- W aplikacji SUPLA należy włączyć wyszukiwanie urządzenia i jeśli pojawi się pytanie o sieć urządzenia wskazać SUPLA-AAFF

- Szczegółowa instalacja: https://docs.google.com/document/d/16kpUtxsnjw5PnmqxU1OxcAFQ2O78mgNJ2Iljd1y7DOY/edit?pli=1#heading=h.t42ha2cg7wg

**Build i wgranie**

- Plaformio w standardzie zapewnia możliwość kompilacji oraz upload kodu

**Build**

- wchodzimy w PlatformIo
- wybieramy jesli nie sa pokazane Task -> ... u góry tablicy w PlatformIo
- wybieramy którą wersję configu chcemy kompilowac...
