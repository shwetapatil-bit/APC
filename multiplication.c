// multiplication.c
#include "dil.h"
#include <stdlib.h>
// Helper function to add zeros at the end of the list
void add_zeros(Dlist **head, int count)
{
    Dlist *tail = *head;
    while (tail && tail->next)
        tail = tail->next;

    for (int i = 0; i < count; i++)
    {
        Dlist *new = (Dlist*)malloc(sizeof(Dlist));
        new->data = 0;
        new->next = NULL;
        new->prev = tail;

        if (tail)
            tail->next = new;
        else
            *head = new;

        tail = new;
    }
}
// Function to perform multiplication of two doubly linked list numbers
void multiplication(Dlist *op1, Dlist *op2, Dlist **res)
{
    if (op1 == NULL || op2 == NULL)
        return;

    // Move to tails
    Dlist *tail1 = op1, *tail2 = op2;
    while (tail1 && tail1->next)
        tail1 = tail1->next;
    while (tail2 && tail2->next)
        tail2 = tail2->next;

    Dlist *result = NULL;
    int shift = 0;

    for (Dlist *n2 = tail2; n2 != NULL; n2 = n2->prev)
    {
        int carry = 0;
        Dlist *temp_list = NULL;

        // Multiply op1 digits
        for (Dlist *n1 = tail1; n1 != NULL; n1 = n1->prev)
        {
            int prod = n1->data * n2->data + carry;
            carry = prod / 10;
// Insert at beginning of temp_list
            Dlist *new = (Dlist*)malloc(sizeof(Dlist));
            new->data = prod % 10;
            new->prev = NULL;
            new->next = temp_list;

            if (temp_list)
                temp_list->prev = new;

            temp_list = new;
        }

        if (carry)
        {
            // Insert remaining carry
            Dlist *new = (Dlist*)malloc(sizeof(Dlist));
            new->data = carry;
            new->prev = NULL;
            new->next = temp_list;

            if (temp_list)
                temp_list->prev = new;

            temp_list = new;
        }

        // FIXED SHIFTING LOGIC
        // Move to tail of partial result
        Dlist *temp_tail = temp_list;
        while (temp_tail && temp_tail->next)
            temp_tail = temp_tail->next;

        add_zeros(&temp_tail, shift);

        // Add partial result to final result
        Dlist *sum = NULL;
        addition(result, temp_list, &sum);

        // Free previous result
        while (result)
        {
            Dlist *next = result->next;
            free(result);
            result = next;
        }

        // Free temp_list
        while (temp_list)
        {
            Dlist *next = temp_list->next;
            free(temp_list);
            temp_list = next;
        }

        result = sum;
        shift++;
    }

    // Remove leading zeros
    while (result && result->data == 0 && result->next)
    {
        Dlist *next = result->next;
        free(result);
        result = next;
        result->prev = NULL;
    }

    *res = result;
}
