#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define kayitsayisi 10000
#define kazanansayisi 4
#define minyas 18
// güncel tarihi 2026/12/31
#define guncelyil 2026
#define guncelay 12
#define guncelgun 31
typedef struct {
    char ad[25];
    char soyad[25];
    int dogumtarih; // yyyymmdd şeklinde tutulur
    int olumtarih;  // hayattaysa 0 yazıyor değilse ölüm tarihi yazıyor

}kisi;

int yashesapla(int dogumtarih);
int oncedensecildimi (const int *secilenler ,int mevcutsayac,int aranan);
int kurallarauygunmu(const kisi *k);
int main(void) {
    //burda nufus.bin dosyasını nufusdosyası pointerına atıyoruz ve onu sadece binary olarak oku diye açıyoruz
    FILE *nufusdosyasi=fopen ("C:\\Users\\mehme\\Desktop\\proje\\ nufus.bin", "rb");
    if (nufusdosyasi==NULL) {
        printf ("dosya acilamadi\n");
        return 1;
    }
    //burada ise kazanankisiler.txt diye bir dosya oluşturuyoruz onu kazanankisiler pointerina atıyoruz
    // bu dosyayıda write modunda açıyoruz
    FILE *kazanankisiler=fopen("C:\\Users\\mehme\\Desktop\\proje\\ kazanankisiler.txt" , "w");
            if (kazanankisiler==NULL) {
                printf("dosyaacilmadi\n");
                fclose(nufusdosyasi);
                return 1;
             }
    //rand fonksiypnu başlangıç değerini sabit tutup bi sayı verir fakat o şekilde hep aynı kişi çıkar
    //srand ile başlangıç deperini hep değiştiriyoruz onuda bilgisayarın saniye bölümünden rastgele bir sayı alarak yapıyoruz
         srand((unsigned int)time(NULL));
        int secilennumaralar[kazanansayisi];  //dizi değişkeni belirledik
        kisi kazananlar[kazanansayisi]; //struct değişkeni belirledik
        kisi gecicikisiler;//struct değişkeni belirledik
        int kazanankisisayisi=0;
        int denemesayisi=0;
        int rastgeleindeks;

    //döngü kullanarak bi tane sayı alıyoruz
    while (kazanankisisayisi<kazanansayisi) {
        denemesayisi++;
    rastgeleindeks=rand()%(kayitsayisi);
        // sonra bu sayıyı if ile önceden seçildimi diye bakıyoruz fonksiyona gidiyoruz
        if (oncedensecildimi(secilennumaralar,kazanankisisayisi ,rastgeleindeks)) {
            continue;// whilea geri dönüyoruz
        }
        //eğer seçilmediyse nufusdosyasında o bayt konumuna gidiyoruz
      fseek (nufusdosyasi,rastgeleindeks*sizeof(kisi),SEEK_SET);
       //ordaki bir kişiyi okuyup geçici kişiler structına atıyoruz
        //!=1 ile kontrol edilmesinin sebebide fread okuyabildiyse 1 döndürür okuyamadıysa 0 döndürür o zamanda whilea geri döneriz
        if (fread(&gecicikisiler,sizeof(kisi),1,nufusdosyasi)!=1) {
           continue;// whilea geri dönüyoruz
       }
        //geçiçi kişiler structını kurallar uygunmu fonksiyonunda bakıyoruz
        if (kurallarauygunmu(&gecicikisiler)) {
            secilennumaralar[kazanankisisayisi]=rastgeleindeks;//eğer uygunsa rastgele indeks numarasını atıyoruz eğer seçildiyse tekrar seçilmesin diye
            kazananlar[kazanankisisayisi]=gecicikisiler;//geçici kişiler structını kazananlar structına atıyoruz
            kazanankisisayisi++;// kazanan kişi sayısını artırıyoruz ki döngğ durabilsin
        }
     //whiledaki döngü sağlanana kadar devam ediyoruz
    }
    for (int i=0;i<kazanansayisi;i++) {
        //ekrana yazdırıyoruz kazanan kişileri
        printf("kazanan kisi: %s",kazananlar[i].ad);
        printf(" %s",kazananlar[i].soyad);
        printf(" %d\n",yashesapla(kazananlar[i].dogumtarih));
        //burdada dosyanın içine yazıyoruz
        fprintf(kazanankisiler,"kazanan kisi: %s",kazananlar[i].ad);
        fprintf(kazanankisiler," %s",kazananlar[i].soyad);
        fprintf(kazanankisiler," %d yasinda \n",yashesapla(kazananlar[i].dogumtarih));

}
//burdada kaç deneme yapıldığını yazıyoruz bunuda bilerekten döngünün dışında bırakıyoruz
    printf("kac deneme yapildi: %d ",denemesayisi);
    fprintf(kazanankisiler,"kac deneme yapildi: %d",denemesayisi);
    //açtığımız dosyaları kapatabiliriz
    fclose(kazanankisiler);
    fclose(nufusdosyasi);
    return 0;
}



// yaş hesaplamayı burdaki fonksiyona atadık
int yashesapla(int dogumtarih) {
    int yil=dogumtarih/10000;
    int ay = (dogumtarih/100)%100;
    int gun=dogumtarih%100;
  int yas =guncelyil-yil;
    if (guncelay < ay || (guncelay == ay && guncelgun < gun)) {
        yas--;
    }return yas;
    }

//burada rastgele üretilen sayı önceden çıkmışmı çıkmamışmı onu kontrol ediyoruz
int oncedensecildimi (const int *secilenler ,int mevcutsayac,int aranan) {
    for (int i=0;i<mevcutsayac;i++) {
        if (secilenler[i] == aranan) return 1;
    }
    return 0;
}

// buradaa ise bize verilen kurallara uyuyor mu onu test ediyoruz yaşını ve ölüp ölmediğine bakıyoruz
int kurallarauygunmu(const kisi *k) {
int yas=yashesapla(k->dogumtarih);
    if (k->olumtarih==0 &&  yas>=minyas ) {
        return 1;
    }
    return 0;

}