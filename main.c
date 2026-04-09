/*
Name = Samiksha Tatyaso Mane
Date = 22-11-2025
Project Name = Arbritrary Precision Calculator
Description = This program performs arbitrary precision arithmetic operations
              (addition, subtraction, multiplication, division) on large integers
              represented as doubly linked lists.
*/

#include<stdio.h>
#include "dil.h"
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

// Function to insert a new node at the end of the doubly linked list
void insert_last(Dlist **head, int data)
{
    // Create a new node
    Dlist *new = (Dlist*)malloc(sizeof(Dlist));
    // Initialize the new node
    new->data = data;
    new->next = NULL;
    new->prev = NULL;
// If the list is empty, make the new node the head
    if(*head == NULL)
    {
        *head = new;
        return;
    }
    // Traverse to the end of the list
    Dlist *temp = *head;
    while(temp->next != NULL) 
    {
        temp = temp->next;
    }
// Link the new node at the end
    temp->next = new;
    new->prev = temp;

}

// Function to print the doubly linked list
void print_list(Dlist *head)
{
    printf("head <-> ");
    while(head && head->prev)
        head = head->prev;

    while(head)
    {
        printf("%d", head->data);
        if(head->next)
            printf(" <-> ");
        head = head->next;
    }
    printf(" <-> tail\n");
}
// Function to check if a string represents a valid integer number
int is_number(const char *str)
{
    int i = 0;
    if(str[0] == '-')
    {
        i =  1;   
    }
    if(str[i] == '\0')
    {
        return 0; 
    }

    for(; str[i]; i++)
    {
        if(!isdigit((unsigned char)str[i]))
        {
            return 0;
        }
    }
    return 1;
}
// Main function
int main(int argc, char *argv[])
{
    /* ---------- SAFE VALIDATION (NO SEGFAULT) ---------- */
// Validate number of arguments
    if (argc != 4)
    {
        printf("\nInvalid Arguments!\n");
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        printf("Example: %s 25 + 35\n", argv[0]);
        return 1;
    }

    /* check operator BEFORE using argv[1]/argv[3] */
    char op = argv[2][0];
    if (op!='+' && op!='-' && op!='*' && op!='x' && op!='/')
    {
        printf("\nInvalid Operator! Use +  -  *  /  or x\n");
        return 1;
    }

    /* validate operands BEFORE processing */
    if (!is_number(argv[1]))
    {
        printf("\nOperand 1 must be digits only!\n");
        return 1;
    }
// Validate second operand
    if (!is_number(argv[3]))
    {
        printf("\nOperand 2 must be digits only!\n");
        return 1;
    }


    printf("\nArguments are correct..!\n");

    /* ---------------------------------------------------- */
    /* ---------- YOUR ORIGINAL CODE CONTINUES ------------ */
    /* ---------------------------------------------------- */
// Variables to track signs of operands
    int s1 = 0, s2 = 0;
    char *str1 = argv[1];
    char *str2 = argv[3];
    int i = 0, j = 0;
// Check for negative signs
    if(str1[0] == '-')
    {
        i++;
        s1 = 1;
    }
    if(str2[0] == '-')
    {
        s2 = 1;
        j++;
    }

    while(str1[i] == '0' && str1[i+1] != '\0')
        i++;
    while(str2[j] == '0' && str2[j+1] != '\0')
        j++;
// Calculate lengths of the numbers
    int len1 = strlen(str1 + i);
    int len2 = strlen(str2 + j);
// If both numbers are zero, print zero and exit
    Dlist *op1 = NULL;
    Dlist *op2 = NULL;
    Dlist *res = NULL;

    int idx;

    if(argv[1][0] == '-')
        idx = 1;
    else
        idx = 0;

    while(argv[1][idx] == '0' && argv[1][idx+1] != '\0')
        idx++;

    while(argv[1][idx])
    {
        insert_last(&op1, argv[1][idx] - '0');
        idx++;
    }

    if(argv[3][0] == '-')
        idx = 1;
    else 
        idx = 0;

    while(argv[3][idx] == '0' && argv[3][idx+1] != '\0')
        idx++;

    while(argv[3][idx])
    {
        insert_last(&op2, argv[3][idx] - '0');
        idx++;
    }

    printf("==================================================\n");
    printf("\nOperand1 as list: ");
    print_list(op1);

    printf("\nOperand2 as list: ");
    print_list(op2);

    printf("\n===================================================\n");
    printf("                      Result                     \n");
    printf("===================================================\n");
// Perform operation based on the operator
    switch(op)
    {
        // Addition
        case '+':
        {
            if(s1 == s2)
            {
                addition(op1, op2, &res);
                if(s1)
                    printf("-");
            }
            else
            {
                
                int cmp = compare(op1, op2);

                if(cmp == 0)
                {
                    printf("0\n");
                    break;
                }
                else if(cmp > 0)
                {
                    substraction(op1, op2, &res);
                    if(s1)
                        printf("-");
                }
                else
                {
                    substraction(op2, op1, &res);
                    if(s2)
                        printf("-");
                }
            }
// Print the result
            Dlist *curr = res;
            while(curr && curr->prev) curr = curr->prev;
            while(curr && curr->data == 0 && curr->next) curr = curr->next;
            while(curr) { printf("%d", curr->data); curr = curr->next; }
            printf("\n");
            break;
        }
// Subtraction
        case '-':
        {
            int cmp = compare(op1, op2);

            if(s1 != s2)
            {
                addition(op1, op2, &res);
                if(s1) printf("-");
            }
            else if(cmp == 0)
            {
                printf("0\n");
                break;
            }
            else if(cmp > 0)
            {
                substraction(op1, op2, &res);
                if(s1) printf("-");
            }
            else
            {
                substraction(op2, op1, &res);
                if(!s1) printf("-");
            }
// Print the result
            Dlist *curr = res;
            while(curr && curr->prev) curr = curr->prev;
            while(curr && curr->data == 0 && curr->next) curr = curr->next;
            while(curr) { printf("%d", curr->data); curr = curr->next; }
            printf("\n");

            print_list(res);
            break;
        }
// Multiplication
        case '*':
        case 'x':
        {
            multiplication(op1, op2, &res);
            if(s1 ^ s2) printf("-");
// Print the result
            Dlist *curr = res;
            while(curr && curr->prev) curr = curr->prev;
            while(curr && curr->data == 0 && curr->next) curr = curr->next;
            while(curr) { printf("%d", curr->data); curr = curr->next; }
            printf("\n");
            break;
        }
// Division
        case '/':
        {
            division(op1, op2, &res);
            if(s1 ^ s2) printf("-");
// Print the result
            Dlist *curr = res;
            while(curr && curr->prev) curr = curr->prev;
            while(curr && curr->data == 0 && curr->next) curr = curr->next;
            while(curr) { printf("%d", curr->data); curr = curr->next; }
            printf("\n");
            break;
        }
// Invalid operator
        default:
            printf("\nInvalid Operator!\n");
    }

    return 0;
}
