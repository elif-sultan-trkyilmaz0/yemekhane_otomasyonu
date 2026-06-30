#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

//23100011055
//ELIF SULTAN TURKYILMAZ

struct uye
{ int uyekayitno;
  char tc[15];
  char adi[20];
  char soyadi[30];
  char cinsiyet[1];
  char dogumtarihi[20];
  char telefon[30];
  char mail [50];
  struct uye *yeni;
};
struct uye *uyeler = NULL; //uyeleri tutan yer

struct yemekmenu
{   int ay;
    int gun;
    int yil;
    char anayemek[50];
    char corba[50];
    char tatli[50];
    char yanurun[50];
    struct yemek *yeni2;
};
struct yemek*yemekmenuler = NULL; //yemekleri tutan yer

struct uyeyemek
{char ad[20] ;
 int kayitno;
 char soyad[30];
 int gunsayisi;
 float fiyat;
 struct uyeyemek*yeni3;
 };
 struct uyeyemek*fiyatlar =NULL;//fiyat bilgilerini tutan yer


int menu();
void uyeislemleri();
void uyeekle();
void uyesilme();
void uyelistele();
void uguncelleme();
void uyeara();
void menuislemleri();
void menukayit();
void menusilme();
void menulistele();
void uyeyemekislemleri();
void uyeyemekkayit();
void uyeyemeklistele();



int main()
{
    menu();
    return 0;
}
int menu ()
{   system("cls");
    int secim;
    printf ("\t***YEMEKHANEMIZE HOSGELDINIZ***\n\n");
    printf ("1-UYE ISLEMLERI\n");
    printf ("2-MENU ISLEMLERI\n");
    printf ("3-YEMEK SECIM ISLEMLERI\n");
    printf ("0-PROGRAMI KAPAT\n\n");
    printf ("SECIMINIZ:");
    scanf("%d",&secim);
    switch(secim)
    {
    case 1:
        uyeislemleri();
        break;
    case 2 :
        menuislemleri();
        break;
    case 3 :
        uyeyemekislemleri();
        break;
    case 0:
        printf ("PROGRAMI KAPATTINIZ.");
        break;
    default :
        printf("HATALI SECIM YAPTINIZ!\n");
        return menu();
    }

}

int kayitNoKontrol(int uyekayitno) {
    struct uye *gecici = uyeler;
    while (gecici != NULL) {
        if (gecici->uyekayitno == uyekayitno) {
            return 1;
        }
        gecici = gecici->yeni;
    }
    return 0;
}
int tarihKontrol(int gun, int ay, int yil) {
    struct yemekmenu *gecici = yemekmenuler;
    while (gecici != NULL) {
        if (gecici->gun == gun && gecici->ay == ay && gecici->yil == yil) {
            return 1;
        }
        gecici = gecici->yeni2;
    }
    return 0;
}
int fkayitKontrol(int kayitno) {
    struct uyeyemek *gecici = fiyatlar;
    while (gecici != NULL) {
        if (gecici->kayitno == kayitno) {
            return 1;
        }
        gecici = gecici->yeni3;
    }
    return 0;
}

void uyeislemleri()
{   system("cls");

    printf ("**UYE ISLEMLERI MENUSUNE GELDINIZ **\n");
    int secim;
    printf("1-Uye Ekleme\n");
    printf("2-Uye Silme\n");
    printf("3-Uyeleri Listele\n");
    printf ("4-Guncelleme\n");
    printf ("5-Uye Ara\n");
    printf ("0-Menuye don\n");
    printf ("Seciminiz:");
    scanf ("%d",&secim);

    switch (secim)
    {
    case 1 :
        uyeekle();
        break;
    case 2:
        uyesilme();
        break;
    case 3:
        uyelistele();
        break;
    case 4:
        uguncelleme();
        break;
    case 5:
        uyeara();
        break;
    case 0:
        menu();
        break;
    default :
        printf("HATALI SECIM YAPTINIZ!");
        return menu();
    }
}
void uyeekle()
{
    system ("cls");

    struct uye *yeniuye = (struct uye*)malloc(sizeof(struct uye));

    int ayniMi = 0;
    while (!ayniMi) {
        printf("Uye Kayit No: ");
        scanf("%d", &yeniuye->uyekayitno);
        getchar(); // \n karakterini temizler
        if (kayitNoKontrol(yeniuye->uyekayitno)) {
            printf("Bu kayit numarasi zaten kullaniliyor! Lutfen farkli bir numara giriniz.\n");
        } else {
            ayniMi = 1;
        }
    }
    printf("Tc Kimlik: ");
    scanf("%s",yeniuye->tc);
    printf("Uye Adi: ");
    gets (yeniuye->adi);
    scanf("%s",yeniuye->adi);
    printf ("Uye Soyadi:");
    gets (yeniuye->soyadi);
    scanf("%s",yeniuye->soyadi);
    printf("Cinsiyet (K/E): ");
    scanf("%s",yeniuye->cinsiyet);
    printf("Dogum Tarihi: ");
    gets (yeniuye->dogumtarihi);
    scanf("%s",yeniuye->dogumtarihi);
    printf("Telefon:");
    scanf("%s",yeniuye->telefon);
    printf("E Mail: ");
    gets(yeniuye->mail);
    scanf("%s",yeniuye->mail);

    yeniuye->yeni=uyeler;
    uyeler = yeniuye;

    printf("Uye basariyla eklendi.\n");
    int secim;
    while (1) {
        printf("Tekrar uye eklemek istermisiniz (evet[1]/hayir[0])?\n");
        scanf("%d", &secim);

        if (secim == 1) {
            uyeekle();
            break;
        } else if (secim == 0) {
            uyeislemleri();
            break;
        } else {
            printf("Yanlis deger girdiniz! Lutfen 1 veya 0 giriniz.\n");
        }
    }
}


void uyesilme()
{
    system("cls");
    int barkodno;
    struct uye *gecici, *eski;//kitaplari kaydirmak icin iki pointer oluşturdum.

    if (uyeler == NULL)
    {
        printf("Silinecek uye yok.\n");
        return;
    }
   int uyeno;
    printf("Silinecek uyenin uye nosunu giriniz: ");
    scanf("%d", &uyeno);
    gecici = uyeler;
    eski = NULL;

    if(gecici!= NULL && gecici->uyekayitno!= uyeno)
    {
        eski = gecici;
        gecici = gecici->yeni;
    }

    if (gecici == NULL)
    {
        printf("Uye bulunamadi. Silme islemi iptal edildi.\n");
        return;
    }

    if (eski == NULL)
    {
        uyeler= gecici->yeni;
    }
    else
    {
        eski->yeni = gecici->yeni;
    }

    free(gecici);//realloc ile silemedim o yuzden free kullandim.
    printf ("Uye basariyla silindi.\n");
    uyeislemleri();
}
void uyelistele()
{
    system("cls");

    struct uye *gecici = uyeler;

    if (gecici == NULL)
    {
        printf("Liste bos. Listelenecek uye yok.\n");
        return;
    }

    printf("Yemekhanede Kayıtlı Uyeler:\n");

    while (gecici != NULL) // Tüm üyeleri dolaşmak için bir while döngüsü
    {
        printf("Uye Kayit No: %d\n", gecici->uyekayitno);
        printf("Tc Kimlik: %s\n", gecici->tc);
        printf("Uye Adi: %s\n", gecici->adi);
        printf("Uye Soyadi: %s\n", gecici->soyadi);
        printf("Cinsiyet: %s\n", gecici->cinsiyet);
        printf("Dogum Tarihi: %s\n", gecici->dogumtarihi);
        printf("Telefon No: %s\n", gecici->telefon);
        printf("E Mail: %s\n", gecici->mail);
        printf("----------------------\n");

        gecici = gecici->yeni; // Sonraki üyeye geç
    }
    int secim;
    while (1) {
        printf("Uyeler listelendi. Onceki menuye donmek icin 1'i tuslayiniz:\n");
        scanf("%d",&secim);
        if (secim == 1) {
            uyeislemleri();
        } else {
            printf("Yanlis deger girdiniz! Lutfen 1  giriniz.\n");
        }
    }
}

void uguncelleme()
{
    system("cls");

    int uyekayitnosu;
    struct uye *gecici;

    if (uyeler == NULL)
    {
        printf("Guncellenecek uye yok.\n");
        return uyeislemleri();
    }

    printf("Guncellenecek uyenin kayit nosunu giriniz: ");
    scanf("%d", &uyekayitnosu);

    gecici = uyeler;
    while (gecici != NULL && gecici->uyekayitno != uyekayitnosu)
    {
        gecici = gecici->yeni;
    }

    if (gecici == NULL)
    {
        printf("Uye bulunamadi. Guncelleme islemi iptal edildi.\n");
        return uyeislemleri();
    }

    printf("Uye Kayit No: %d\n", gecici->uyekayitno);
    printf("Yeni bilgileri giriniz:\n");

    printf("Uye Adi: ");
    scanf("%s", gecici->adi);

    printf("Uye Soyadi: ");
    scanf("%s", gecici->soyadi);

    printf("Cinsiyet (K/E): ");
    scanf("%s", gecici->cinsiyet);

    printf("Dogum Tarihi (GG/AA/YYYY): ");
    scanf("%s", gecici->dogumtarihi);

    printf("Telefon: ");
    scanf("%s", gecici->telefon);

    printf("E Mail: ");
    scanf("%s", gecici->mail);

    printf("Uye basariyla guncellendi.\n");

    uyeislemleri();
}

void uyeara()
{
    system("cls");

    int arananuye;
    struct uye *gecici = uyeler;
    int bulundu = 0;

    if (gecici == NULL)
    {
        printf("Aranacak uye yok.\n");
        return;
    }

    printf("Aranacak uyenin uye kayit numarasini giriniz: ");
    scanf("%d", &arananuye);

    printf("Aranan Uye:\n");
    while (gecici != NULL)
    {
        if (gecici->uyekayitno == arananuye)
        {
            printf("Uye Kayit No : %d\n", gecici->uyekayitno);
            printf("TC: %s\n", gecici->tc);
            printf("Uye Adi: %s\n", gecici->adi);
            printf("Uye Soyadi: %s\n", gecici->soyadi);
            printf("Cinsiyet: %s\n", gecici->cinsiyet);
            printf("Dogum Tarihi: %s\n", gecici->dogumtarihi);
            printf("Telefon: %s\n", gecici->telefon);
            printf("E Mail: %s\n", gecici->mail);
            printf("----------------------\n");

            bulundu = 1;
            int secim;
            printf("Uyeler bulundu. Onceki menuye donmek icin 1'i tuslayiniz:\n");
            scanf("%d",&secim);
            while (secim==1){
                 uyeislemleri();
             }
             }

             gecici = gecici->yeni;
    }

    if (!bulundu)
    {
        printf("Uye bulunamadi.\n");
        uyeislemleri();
    }
}
void menuislemleri()
{
    system("cls");

    printf ("**MENU ISLEMLERI MENUSUNE GELDINIZ **\n");
    int secim;
    printf("1-Menu Kayit\n");
    printf("2-Menu Silme\n");
    printf("3-Menu Listele\n");
    printf ("0-Menuye don\n");
    printf ("Seciminiz:");
    scanf ("%d",&secim);

    switch (secim)
    {
    case 1 :
        menukayit();
        break;
    case 2:
        menusilme();
        break;
    case 3:
        menulistele();
        break;
    case 0:
        menu();
        break;
    default :
        printf("HATALI SECIM YAPTINIZ!");
        return menu();
    }
}
void menukayit() {
    system("cls");

    struct yemekmenu* yenimenu = (struct yemekmenu*)malloc(sizeof(struct yemekmenu));
    if (yenimenu == NULL) {
        printf("Bellek tahsisi basarisiz oldu!\n");
        return;
    }

    int ayniTarihMi = 1;
    while (ayniTarihMi) {
        printf("1-Ocak\n 2-Subat\n 3-Mart\n 4-Nisan\n 5-Mayis\n 6-Haziran\n 7-Temmuz\n 8-Agustos\n 9-Eylul\n 10-Ekim\n 11-Kasim\n 12-Aralik\n menu kaydedilecek ayi seciniz(numarasini giriniz):");
        scanf("%d", &yenimenu->ay);

        printf("Gun giriniz: ");
        scanf("%d", &yenimenu->gun);

        printf("Yil giriniz: ");
        scanf("%d", &yenimenu->yil);

        if (tarihKontrol(yenimenu->gun, yenimenu->ay, yenimenu->yil)) {
            printf("Bu tarih icin zaten bir menu kaydi var. Lutfen farkli bir tarih giriniz.\n");
        } else {
            ayniTarihMi = 0;
        }
    }
    printf("Ana yemek giriniz: ");
    scanf("%49s", yenimenu->anayemek);
    printf("Corba giriniz: ");
    scanf("%49s", yenimenu->corba);
    printf("Tatli giriniz: ");
    scanf("%49s", yenimenu->tatli);
    printf("Yan urun giriniz: ");
    scanf("%49s", yenimenu->yanurun);

    yenimenu->yeni2 = yemekmenuler;
    yemekmenuler = yenimenu;

    printf("Menu basariyla kaydedildi.\n");

    int secim;
    printf("Tekrar menu eklemek istermisiniz (evet[1]/hayir[0])? ");
    while (scanf("%d", &secim) != 1 || (secim != 0 && secim != 1)) {
        printf("Yanlis deger girdiniz! Lutfen 1 veya 0 giriniz: ");
        while (getchar() != '\n');
    }
    if (secim == 1) {
        menukayit();
    } else {
        menuislemleri();
    }
}
void menusilme() {
    system("cls");

    if (yemekmenuler == NULL) {
        printf("Silinecek menu yok.\n");
        return menuislemleri();
    }

    int gun, ay, yil;
    printf("Silmek istediginiz menunun tarihini giriniz.\n");
    printf("Gun (1-31): ");
    scanf("%d", &gun);
    printf("1-Ocak\n 2-Subat\n 3-Mart\n 4-Nisan\n 5-Mayis\n 6-Haziran\n 7-Temmuz\n 8-Agustos\n 9-Eylul\n 10-Ekim\n 11-Kasim\n 12-Aralik\n Ayi seciniz(numarasini giriniz):");
    scanf("%d", &ay);
    printf("Yil: ");
    scanf("%d", &yil);

    struct yemekmenu *gecici = yemekmenuler, *onceki = NULL;

    while (gecici != NULL && (gecici->gun != gun || gecici->ay != ay || gecici->yil != yil)) {
        onceki = gecici;
        gecici = gecici->yeni2;
    }

    if (gecici == NULL) {
        printf("Belirtilen tarihte bir menu bulunamadi.\n");
        return menuislemleri();
    }


    if (onceki == NULL) {
        yemekmenuler = gecici->yeni2;
    } else {
        onceki->yeni2 = gecici->yeni2;
    }

    free(gecici);
    printf("Menu basariyla silindi.\n");
    menuislemleri();
}
void menulistele(){
    system("cls");

    struct  yemekmenu*gecici = yemekmenuler;

    if (gecici == NULL)
    {
        printf("Liste bos. Listelenecek menu yok.\n");
        return;
    }

    printf("Yemekhane menusu:\n");

    while (gecici != NULL) // Tüm üyeleri dolaşmak için bir while döngüsü
    {
        printf("Tarih:%d. %d. %d\n",gecici->gun,gecici->ay,gecici->yil);
        printf("Ana Yemek: %s\n", gecici->anayemek);
        printf("Corba: %s\n", gecici->corba);
        printf("Tatli: %s\n", gecici->tatli);
        printf("Yan urun: %s\n", gecici->yanurun);
        printf("----------------------\n");

        gecici = gecici->yeni2; // Sonraki üyeye geç
    }
    int secim;
    while (1) {
        printf("Menu listelendi. Onceki menuye donmek icin 1'i tuslayiniz:\n");
        scanf("%d",&secim);
        if (secim == 1) {
            menuislemleri();
        } else {
            printf("Yanlis deger girdiniz! Lutfen 1  giriniz.\n");
        }
    }
}
void uyeyemekislemleri(){
  system("cls");

    printf ("**UYE YEMEK ISLEMLERI MENUSUNE GELDINIZ **\n");
    int secim;
    printf("1-Uye Yemek Kayit\n");
    printf("2-Uye Yemek Listele\n");
    printf ("0-Menuye don\n");
    printf ("Seciminiz:");
    scanf ("%d",&secim);

    switch (secim)
    {
    case 1 :
        uyeyemekkayit();
        break;
    case 2:
        uyeyemeklistele();
        break;
    case 0:
        menu();
        break;
    default :
        printf("HATALI SECIM YAPTINIZ!");
        return menu();
    }
}

void uyeyemekkayit(){

    system("cls");
    int gunlukfiyat=30; // yemekhaneden yemek almak için ödenmesi gereken
    struct uyeyemek* yenifiyat = (struct uyeyemek*)malloc(sizeof(struct uyeyemek));
    int ayniMi = 0;
    while (!ayniMi) {
        printf("Uye Kayit No: ");
        scanf("%d", &yenifiyat->kayitno);
        getchar(); // \n karakterini temizler
        if (fkayitKontrol(yenifiyat->kayitno)) {
            printf("Bu kayit numarasi zaten kullaniliyor! Lutfen farkli bir numara giriniz.\n");
        } else {
            ayniMi = 1;
        }
    }

    printf("Adiniz:");
    scanf("%s",yenifiyat->ad);
    printf("Soyadiniz:");
    scanf("%s",yenifiyat->soyad);
    printf("Yemekhaneden kac gun yemek yiyeceksiniz:");
    scanf("%d",&yenifiyat->gunsayisi);
    yenifiyat->fiyat=yenifiyat->gunsayisi*gunlukfiyat;
    yenifiyat->yeni3=fiyatlar;
    fiyatlar = yenifiyat;

    printf("Uye ve fiyat bilgileri kaydedildi.\n");
    int secim;
     while (1) {
        printf("Tekrar kayit yapmak istermisiniz (evet[1]/hayir[0])?\n");
        scanf("%d", &secim);

        if (secim == 1) {
            uyeyemekkayit();
            break;}
        if (secim==0){
            uyeyemekislemleri();
        }
         else {
            printf("Yanlis deger girdiniz! Lutfen 1 veya 0 giriniz.\n");
        }
    }
}

void uyeyemeklistele(){

    system("cls");

    struct uyeyemek *gecici = fiyatlar;

    if (gecici == NULL)
    {
        printf("Liste bos. Listelenecek uye yok.\n");
        return;
    }

    printf("Yemekhanede Kayitli Uyelerin Fiyat Bilgileri:\n");

    while (gecici != NULL)
    {
        printf("Uye Kayit No: %d\n", gecici->kayitno);
        printf("Uye Adi: %s\n", gecici->ad);
        printf("Uye Soyadi: %s\n", gecici->soyad);
        printf("Uyenin yemek aldigi gun sayisi: %d\n", gecici->gunsayisi);
        printf("Uyenin odemesi gereken fiyat: %.2f\n", gecici->fiyat);
        printf("----------------------\n");

        gecici = gecici->yeni3;

    int secim;
    while (1) {
        printf("Uyelerin fiyat bilgileri listelendi. Onceki menuye donmek icin 1'i tuslayiniz:\n");
        scanf("%d", &secim);
        if (secim == 1) {
            uyeislemleri();
            break;
        } else {
            printf("Yanlis deger girdiniz! Lutfen 1 giriniz.\n");
        }
    }
}

}








