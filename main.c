#include <stdio.h>
#include <string.h>

// Sayıyı Mors'a çeviren fonksiyon
void sayidanMorsaCevir(char *morsa, int sayi)
//morsa- sonucun yazılacağı yer, sayi- çevrilecek sayı
{
    //Rakamların Mors tablosu, 0-9'a kadar 10 tane sayı var
    char *mors[10] = {"-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."};

    //Sayının yazı halini rakamlar dizisinde koyacağız
    char rakamlar[20];

    //Sayıyı yazıya çeviren fonksiyon, yani string'e çevirir
    sprintf(rakamlar, "%d", sayi);


    // 123 1 2 3

    //sonuçta strcat boş yerden eklemeye başlar
    morsa[0]= '\0';


    for (int i=0; rakamlar[i]!= '\0'; i++)
    {
        //morsa dizisinin sonuna kodları ekler
        strcat(morsa, mors[rakamlar[i] - '0']);   //ASCII tablodaki değerleri sayıya çevir
        strcat(morsa, " "); // kodlar arası boşluk
    }
}

int main()
{
    //dosyalar
    FILE *hatalar, *mors;

    int sayi; //dosyadaki sayı

    char kod[100]; //morsa halinde sayı

    hatalar= fopen("hatalar.dat", "r"); //dosyayı açar ve "r" okur
    if (hatalar == NULL)
    {
        perror("hatalar.dat acilmadi");
        return 1;
    }

    mors = fopen("mors.txt", "w");// sonuçları yazmak için dosya açar
    if (mors == NULL)
    {
        perror("mors.txt acilmadi");
        //önceki dosyayı kapatır
        fclose(hatalar);
        return 1;
    }

    while (fscanf(hatalar, "%d", &sayi) == 1) //öğe sayısı bir tane
    {
        //sayıyı okur ve morsa çevir, sonucu "kod"a koyar
        sayidanMorsaCevir(kod, sayi);
        fprintf(mors, "%s\n", kod); //sonucu dosyaya yazar
    }
    //dosyaları kapatır
    fclose(hatalar);
    fclose(mors);
    return 0;
}