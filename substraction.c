// substraction.c
#include "dil.h"
#include <stdlib.h>
// Function to perform subtraction of two doubly linked list numbers
void substraction(Dlist *op1, Dlist *op2, Dlist **res)
{
    // Move temp1 to the tail
    Dlist *temp1 = op1;
    while (temp1 && temp1->next)
        temp1 = temp1->next;

    // Move temp2 to the tail
    Dlist *temp2 = op2;
    while (temp2 && temp2->next)
        temp2 = temp2->next;

    int borrow = 0;

    // Process all digits of op1 (op1 must be >= op2)
    while (temp1 != NULL)
    {
        int digit1 = temp1->data - borrow;
        int digit2 = 0;

        if (temp2 != NULL)
            digit2 = temp2->data;

        int sub = 0;

        if (digit1 < digit2) {
            sub = digit1 + 10 - digit2;
            borrow = 1;
        } else {
            sub = digit1 - digit2;
            borrow = 0;
        }

        // Insert result digit at beginning
        Dlist *new = (Dlist *)malloc(sizeof(Dlist));
        new->data = sub;
        new->prev = NULL;
        new->next = *res;

        if (*res)
            (*res)->prev = new;

        *res = new;

        // Move backwards
        temp1 = temp1->prev;
        if (temp2 != NULL)
            temp2 = temp2->prev;
    }

    // Remove leading zeros (after full construction)
    while (*res && (*res)->data == 0 && (*res)->next)
    {
        Dlist *tmp = *res;
        *res = (*res)->next;
        (*res)->prev = NULL;
        free(tmp);
    }
}
