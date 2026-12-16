# Exam 05 by raydogmu

Bu depoda iki küçük C projesi bulunuyor: **BSQ** ve **Life**.

## Projeler

### BSQ

BSQ, bir veya daha fazla haritayı okuyarak engel içermeyen en büyük kareyi
bulur. Seçilen kareyi haritanın dolgu karakteriyle işaretler ve sonuç
haritasını yazdırır. Haritalar komut satırı argümanı olarak verilebilir; dosya
argümanı verilmezse standart girdiden okunur.

### Life

Life, Conway'in Game of Life oyununu sonlu boyutlu bir tahtada simüle eder.
Program, başlangıç tahtasını oluşturmak için standart girdiden hareket ve
çizim komutlarını okur, istenen sayıda yineleme yapar ve son durumu yazdırır.

## Derleme ve çalıştırma

Her projenin kendi Makefile'ı vardır. Komutları ilgili proje dizininde
çalıştırın:

```sh
cd BSQ
make          # Derler ve birlikte gelen harita örneklerini çalıştırır
make re       # bsq programını yeniden derler
make debug    # Derler ve Valgrind ile çalıştırır
make fclean   # bsq programını siler
```

```sh
cd Life
make          # Derler ve birlikte gelen örneği çalıştırır
make debug    # Girdi örneğini Valgrind ile derleyip çalıştırır
make fclean   # a.out programını siler
```

Derlemeden sonra BSQ'yi bir harita dosyasıyla çalıştırmak için:

```sh
./bsq maps/map1
```

Life, argüman olarak tahtanın genişliğini, yüksekliğini ve yineleme sayısını
alır. Başlangıç çizim komutlarını standart girdiden okur:

```sh
echo 'sdxddssaaww' | ./a.out 5 5 0
```

## Notlarım

Girdiğim sınavda BSQ vardı ve 10 test içeriyordu. `map1`, `map2` ve `map3`
kesinlikle vardı; son harita ise `map8`'e benzeyen devasa bir haritaydı. Bence
sınav hiçbir hata durumunu test etmiyor. Bu projeyle geçtiğimi söyleyebilirim.

## BSQ harita gösterimi

BSQ, haritayı dinamik olarak ayrılmış tek boyutlu bir `int *` dizisinde tutar.
`r` satırındaki ve `c` sütunundaki hücrenin indeksi `r * width + c` şeklinde
hesaplanır. Engel hücreleri `0`, boş hücreler başlangıçta `1` değerini alır.

Algoritma daha sonra aynı diziyi dinamik programlama için yeniden kullanır.
Kenar olmayan her boş hücreye `1 + min(sol, üst, sol-üst)` değerini yazar. Bu
değer, o hücrede biten en büyük engelsiz karenin kenar uzunluğunu ifade eder.
En büyük kare bulunduktan sonra karedeki hücreler `-1` olarak işaretlenir ve
dolgu karakteriyle yazdırılır.
