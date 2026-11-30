#include "utils.h"

void write_reg32(unsigned long addr, unsigned int val)
{
    *(volatile unsigned int *)addr = val;
}

unsigned int read_reg32(unsigned long addr)
{
    return *(volatile unsigned int *)addr;
}

void write_addr64(unsigned long addr, unsigned long val)
{
    *(volatile unsigned long *)addr = val;
}

unsigned long read_addr64(unsigned long addr)
{
    return *(volatile unsigned long *)addr;
}

int get_current_el(void)
{
    unsigned long el;
    __asm__ volatile("mrs %0, CurrentEl" : "=r" (el));
    return (el >> 2) & 0x3;
}

void vector_init(void)
{
    unsigned long addr;
    /* set vectr base address reg to vectors */
    __asm__ volatile("adr %0, vectors" : "=r" (addr));
    __asm__ volatile("msr vbar_el1, %0\n\t" "isb" : : "r" (addr) : "memory");
}

void enable_irq(void)
{
    __asm__ volatile("msr daifclr, #2" ::: "memory");
}

void disable_irq(void)
{
    __asm__ volatile("msr daifset, #2" ::: "memory");
}

int strlen(const char *s)
{
    unsigned int len = 0;
    while (*s) {
        s++;
        len++;
    }
    return len;
}

int strcmp(const char *s1, const char *s2)
{
    unsigned int s1_sz = strlen(s1);
    unsigned int s2_sz = strlen(s2);
    if (s1_sz != s2_sz)
        return -1;
    for (unsigned int i = 0; i < s1_sz; i++) {
        if (*(s1 + i) != *(s2 + i))
            return -1;
    }
    return 0;
}

char *strchr(const char *s, int c)
{
    while (*s) {
        if (*s == c) {
            return s;
        }
        s++;
    }
    return NULL;
}

int memcmp(const void *a, const void *b, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        if (((char *)a)[i] < ((char *)b)[i]) {
            return -1;
        }
        if (((char *)a)[i] > ((char *)b)[i]) {
            return 1;
        }
    }
    return 0;
}
