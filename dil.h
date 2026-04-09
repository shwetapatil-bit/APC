// header file dil.h
#ifndef DLL_H
#define DLL_H

#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#define SUCCESS 0
#define FAILURE 1

// Definition of the doubly linked list node
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}Dlist;
// Function prototypes

// Function to insert a new node at the end of the doubly linked list
void insert_last(Dlist **head, int data);

// Function to print the doubly linked list
void print_list(Dlist *head);

//function to add two doubly linked list numbers
void addition(Dlist *op1, Dlist *op2, Dlist **res);

// Function to perform subtraction of two doubly linked list numbers
void substraction(Dlist *op1, Dlist *op2, Dlist **res);

//function to perform division of two doubly linked list numbers
void division(Dlist *op1, Dlist *op2, Dlist **res);

// Function to perform multiplication of two doubly linked list numbers
void multiplication(Dlist *op1, Dlist *op2, Dlist **res);

// Function to compare two doubly linked list numbers
int compare(Dlist *op1, Dlist *op2);

#endif

 

 

