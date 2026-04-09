// addition.c

#include "dil.h"
#include <stdlib.h>

void addition(Dlist *op1, Dlist *op2, Dlist **res)
{
    // move temp1 to the last node of op1
    Dlist *temp1 = op1;
    while (temp1 && temp1->next)
        temp1 = temp1->next;

    // move temp2 to the last node of op2
    Dlist *temp2 = op2;
    while (temp2 && temp2->next)
        temp2 = temp2->next;

    int carry = 0;
// Traverse both lists from the end to the beginning
    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        int digit1 = 0, digit2 = 0;

        if (temp1)
            digit1 = temp1->data;

        if (temp2)
            digit2 = temp2->data;

        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        int res_dig = sum % 10;

        // Insert at beginning of result
        Dlist *new = (Dlist*)malloc(sizeof(Dlist));
        new->data = res_dig;
        new->prev = NULL;
        new->next = *res;

        if (*res)
            (*res)->prev = new;

        *res = new;

        if (temp1)
            temp1 = temp1->prev;

        if (temp2)
            temp2 = temp2->prev;
    }

    // Removing leading zeros (if any)
    while (*res && (*res)->data == 0 && (*res)->next)
    {
        Dlist *tmp = *res;
        *res = (*res)->next;
        (*res)->prev = NULL;
        free(tmp);
    }
}
