#include "common.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef uint32_t size_t ;

void putchar(char c);

void memset(void *buff, char c, size_t n)
{
        uint8_t *p = (uint8_t *) buff;

        while(n--){
                *p = c;
                p++;
        }

}

void memcpy(void *dest, const void *src, size_t n)
{
        uint8_t *d = (uint8_t *) dest;
        uint8_t *s = (uint8_t *) src;

        while(n--){
                *d = *s;
                d++;
                s++;
        }
}

char *strcpy(char *dest, const char *src)
{

        char *d = dest;

        while(*src != '\0'){
                *d = *src;
                d++;
                src++;
        }

        return dest;
}

int strcmp(const char *s, const char *t)
{
        while(*s == *t && *s != '\0'){
                s++;
                t++;
        }
        if((*s == *t) == '\0'){
                return 0;
        }

        // the standard says that strcmp compares two chars as unsigned char.
        else if((unsigned char)*s > (unsigned char)*t){
                return 1;
        }

        else
                return -1;
}

void printf(const char *fmt, ...)
{
        va_list vargs;
        va_start(vargs, fmt);

        while(*fmt){
                if(*fmt == '%'){
                        fmt++;
                        switch(*fmt){
                                case '\0':
                                        putchar(*fmt);
                                        goto end;

                                case '%':{
                                        putchar(*fmt);
                                        break;
                                 }

                                case 's':{
                                        const char *s = va_arg(vargs, const char *);
                                        while(*s){
                                                putchar(*s);
                                                s++;
                                        }
                                        break;
                                 }

                                case 'd':{

                                        int value = va_arg(vargs, int);
                                        unsigned int magnitude = value;
                                        if(value < 0){
                                                putchar('-');
                                                magnitude = -magnitude;
                                        }

                                        unsigned int divisor = 1;
                                        while(magnitude / divisor > 9){
                                                divisor *= 10;
                                        }

                                        while(divisor > 0){
                                                putchar('0' + magnitude / divisor);
                                                magnitude %= divisor;
                                                divisor /= 10;
                                        }

                                        break;
                                 }

                                case 'x':{
                                        unsigned int value = va_arg(vargs, unsigned);
                                        for(int i=7; i>=0; i--){
                                                unsigned index = (value >> (i*4)) & 0xf;
                                                putchar("0123456789abdcde"[index]);
                                        }
                                        break;
                                 }
                        }
                }
                else{
                        putchar(*fmt);
                }
                fmt++;
        }
end :
        va_end(vargs);
}

