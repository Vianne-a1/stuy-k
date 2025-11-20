#include <stdio.h>

int main() {
// 1 and 2
    char c = 'Z';
    int i = 31;
    long l = 314;

    printf("c: %c, Hex: %p, Decimal: %lu\n", c, &c, (long)&c);
    printf("i: %i, Hex: %p, Decimal: %lu\n", i, &i, (long)&i);
    printf("l: %lu, Hex: %p, Decimal: %lu\n", l, &l, (long)&l);

    printf("\n===========================================================\n\n");

//3
    char *PTRc = &c;
    int *PTRi = &i;
    long *PTRl = &l;
//4
    printf("PTRc points to: %c\n", *PTRc);
    printf("PTRi points to: %d\n", *PTRi);
    printf("PTRl points to: %ld\n", *PTRl);
    printf("\n===========================================================\n\n");
    //5
    *PTRc = 'B';
    *PTRi = 20;
    *PTRl = 2000;

    printf("New Values\n");
    printf("c: %c, Hex: %p, Decimal: %lu\n", c, &c, (long)&c);
    printf("i: %i, Hex: %p, Decimal: %lu\n", i, &i, (long)&i);
    printf("l: %lu, Hex: %p, Decimal: %lu\n", l, &l, (long)&l);
        printf("\n===========================================================\n\n");

//6
    unsigned int u = 1 + 2 + 4 + 256 + 512 + 1024 ; 


    int *PTRint = (int*)&u;
    char *PTRchar = (char*)&u;
//7
    printf("PTRint: %p, PTRint points to: %d\n", (void*)PTRint, *PTRint);
    printf("PTRchar: %p, PTRchar points to: %d\n", (void*)PTRchar, *PTRchar);
    printf("\n===========================================================\n\n");
//8
    printf("Unsigned int in decimal: %u\n", u);
    printf("Unsigned int in hex: %x\n", u);
    printf("\n===========================================================\n\n");
//9
    printf("Bytes of the unsigned int:\n\n");
    for (int j = 0; j < sizeof(unsigned int); j++) {
        printf("Byte %d in decimal: %hhu, in hex: %hhx\n", j, PTRchar[j], PTRchar[j]);
    }
    printf("\n===========================================================\n\n");

    printf("Before incrementing bytes:\n\n");
    printf("Unsigned int in decimal: %u, in hex: %x\n", u, u);
    printf("\n===========================================================\n\n");
    for (int j = 0; j < sizeof(unsigned int); j++) {
        PTRchar[j] += 1;
    }
//11
    printf("After incrementing each byte by 1:\n\n");
    printf("Unsigned int in decimal: %u, in hex: %x\n", u, u);
    printf("\n===========================================================\n\n");
    for (int j = 0; j < sizeof(unsigned int); j++) {
        printf("Byte %d in decimal: %hhu, in hex: %hhx\n", j, PTRchar[j], PTRchar[j]);
    }
    printf("\n===========================================================\n\n");
   
    printf("Before adding 16 to each byte:\n\n");
    printf("Unsigned int in decimal: %u, in hex: %x\n", u, u);
    printf("\n===========================================================\n\n");
    for (int j = 0; j < sizeof(unsigned int); j++) {
        PTRchar[j] += 16;
    }
//12
    printf("After adding 16 to each byte:\n\n");
    printf("Unsigned int in decimal: %u, in hex: %x\n", u, u);
    printf("\n===========================================================\n\n");
    for (int j = 0; j < sizeof(unsigned int); j++) {
        printf("Byte %d in decimal: %hhu, in hex: %hhx\n", j, PTRchar[j], PTRchar[j]);
    }

    return 0;
}
