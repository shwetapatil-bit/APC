// division.c
#include "dil.h"
#include <stdlib.h>

/* -------- COMPARE FUNCTION -------- */
int compare(Dlist *op1, Dlist *op2)
{
    /* Move to the beginning (MSD) */
    while (op1 && op1->prev)
        op1 = op1->prev;

    while (op2 && op2->prev)
        op2 = op2->prev;

    /* Find lengths */
    int l1 = 0, l2 = 0;
    
    Dlist *temp1 = op1, *temp2 = op2;

    while (temp1)
    {
        l1++;
        temp1 = temp1->next;
    }

    while (temp2)
    {
        l2++;
        temp2 = temp2->next;
    }

    /* Compare lengths */
    if (l1 > l2) return 1;
    if (l1 < l2) return -1;

    /* Compare digit by digit */
    temp1 = op1;
    temp2 = op2;

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }
    return 0;
}


/* -------- COPY LIST -------- */
Dlist *copy_list(Dlist *temp3)
{
    if (!temp3)
        return NULL;

    while (temp3->prev)
        temp3 = temp3->prev;

    Dlist *copy = NULL, *tail = NULL;

    while (temp3)
    {
        Dlist *new = malloc(sizeof(Dlist));
        new->data = temp3->data;
        new->next = NULL;
        new->prev = tail;

        if (tail)
            tail->next = new;
        else
            copy = new;

        tail = new;
        temp3 = temp3->next;
    }
    return copy;
}


/* -------- ZERO CHECK -------- */
int zero(Dlist *num)
{
    if (num == NULL)
        return 1;

    while (num)
    {
        if (num->data != 0)
            return 0;
        num = num->next;
    }
    return 1;
}


/* -------- DIVISION -------- */
void division(Dlist *op1, Dlist *op2, Dlist **res)
{
    /* division by zero */
    if (op2 == NULL || zero(op2))
        return;

    /* If op1 < op2 → result is zero */
    if (compare(op1, op2) < 0)
    {
        *res = malloc(sizeof(Dlist));
        (*res)->data = 0;
        (*res)->next = (*res)->prev = NULL;
        return;
    }

    Dlist *dividend = copy_list(op1);

    /* Create constant "1" */
    Dlist *one = malloc(sizeof(Dlist));
    one->data = 1;
    one->next = one->prev = NULL;

    Dlist *count = NULL;

    /* Repeated subtraction */
    while (compare(dividend, op2) >= 0)
    {
        Dlist *tmp = NULL;

        substraction(dividend, op2, &tmp);

        /* free old dividend */
        while (dividend)
        {
            Dlist *next = dividend->next;
            free(dividend);
            dividend = next;
        }
        dividend = tmp;

        /* increment count */
        if (count == NULL)
        {
            count = copy_list(one);
        }
        else
        {
            Dlist *new_count = NULL;
            addition(count, one, &new_count);

            while (count)
            {
                Dlist *next = count->next;
                free(count);
                count = next;
            }
            count = new_count;
        }
    }

    *res = count;

    /* free remaining memory */
    while (dividend)
    {
        Dlist *next = dividend->next;
        free(dividend);
        dividend = next;
    }

    free(one);
}
