#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEAT 5

// ===== TEXT COLORS =====
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"

// ===== BRIGHT COLORS =====
#define BRED "\033[91m"
#define BGREEN "\033[92m"
#define BYELLOW "\033[93m"
#define BBLUE "\033[94m"
#define BMAGENTA "\033[95m"
#define BCYAN "\033[96m"

// ===== TEXT STYLE =====
#define BOLD "\033[1m"
#define UNDERLINE "\033[4m"

// ===== RESET =====
#define RESET "\033[0m"


// Passenger Node
struct Passenger
{
    int seat;
    char name[50];
    struct Passenger *next;
};

struct Passenger *head = NULL;


// Queue
struct Queue
{
    char name[50];
    struct Queue *next;
};

struct Queue *front = NULL;
struct Queue *rear = NULL;


// Stack
struct Stack
{
    int seat;
    char name[50];
    struct Stack *next;
};

struct Stack *top = NULL;

int seats[MAX_SEAT] = {0};



// ================= QUEUE =================

void enqueue(char *name)
{
    struct Queue *newNode = malloc(sizeof(struct Queue));
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (rear == NULL)
        front = rear = newNode;
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    printf(YELLOW "%s added to waiting queue\n" RESET, name);
}


void dequeue(char *outName)
{
    if (front == NULL)
    {
        outName[0] = '\0';
        return;
    }

    struct Queue *temp = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    strcpy(outName, temp->name);
    free(temp);
}



// ================= STACK =================

void pushStack(char *name, int seat)
{
    struct Stack *newNode = malloc(sizeof(struct Stack));

    strcpy(newNode->name, name);
    newNode->seat = seat;

    newNode->next = top;
    top = newNode;
}


void viewStack()
{
    if (top == NULL)
    {
        printf(YELLOW "No cancelled tickets\n" RESET);
        return;
    }

    struct Stack *temp = top;

    printf(BMAGENTA "\n--- Cancel History ---\n" RESET);

    while (temp != NULL)
    {
        printf(RED "Cancelled Seat %d : %s\n" RESET, temp->seat, temp->name);
        temp = temp->next;
    }
}



// ================= LINKED LIST =================

void bookTicket(char *name)
{
    for (int i = 0; i < MAX_SEAT; i++)
    {
        if (seats[i] == 0)
        {
            seats[i] = 1;

            struct Passenger *newNode = malloc(sizeof(struct Passenger));

            newNode->seat = i + 1;
            strcpy(newNode->name, name);
            newNode->next = NULL;

            if (head == NULL)
                head = newNode;
            else
            {
                struct Passenger *temp = head;

                while (temp->next != NULL)
                    temp = temp->next;

                temp->next = newNode;
            }

            printf(GREEN "\n[Ticket booked for: %s -> Seat %d]\n" RESET, name, i + 1);

            return;
        }
    }

    printf(BOLD RED "!!! Bus Full !!!\n" RESET);
    printf(YELLOW "Adding %s to waiting queue\n" RESET, name);

    enqueue(name);
}



void viewPassengers()
{
    if (head == NULL)
    {
        printf(RED "No passengers booked\n" RESET);
        return;
    }

    struct Passenger *temp = head;

    printf(BOLD BCYAN "\n--- Passenger List ---\n" RESET);

    while (temp != NULL)
    {
        printf(GREEN "Seat %d : %s\n" RESET, temp->seat, temp->name);
        temp = temp->next;
    }
}



void cancelTicket(int seat)
{
    struct Passenger *temp = head;
    struct Passenger *prev = NULL;

    while (temp != NULL)
    {
        if (temp->seat == seat)
        {
            seats[seat - 1] = 0;

            pushStack(temp->name, seat);

            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            printf(RED "Ticket for seat %d cancelled\n" RESET, seat);

            if (front != NULL)
            {
                char waitingName[50];

                dequeue(waitingName);

                if (waitingName[0] != '\0')
                    bookTicket(waitingName);
            }

            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf(RED "Seat %d not found\n" RESET, seat);
}



// ================= MAIN =================

int main()
{
    int choice, seat;
    char name[50];

    // ASCII BUS
    printf(BBLUE " .-------------------------------------------------------------.\n");
    printf("'------..-------------..----------..----------..----------..--.|\n" RESET);

    printf(CYAN "|       \\\\            ||          ||          ||          ||  ||\n" RESET);
    printf(CYAN "|        \\\\           ||          ||          ||          ||  ||\n" RESET);

    printf(YELLOW "|    ..   ||  _    _  ||    _   _ || _    _   ||    _    _||  ||\n" RESET);
    printf(YELLOW "|    ||   || //   //  ||   //  // ||//   //   ||   //   //|| /||\n" RESET);

    printf(MAGENTA "|_.------\"''----------''----------''----------''----------''--'|\n");
    printf(".______________________________________________________________|\n" RESET);

    printf(GREEN " |)|      |       |       |       |    |         |      ||==|  |\n");
    printf(" | |      |  _-_  |       |       |    |  .-.    |      ||==| C|\n" RESET);

    printf(YELLOW " | |  __  |.'.-.' |   _   |   _   |    |.'.-.'.  |  __  | \"__=='\n" RESET);

    printf(RED " '---------'|( )|'----------------------'|( )|'----------\"\"\n");
    printf("             '-'                          '-'\n\n" RESET);


    // TITLE
    printf(BMAGENTA "**************************************************************\n" RESET);
    printf(BOLD BCYAN "*          --- Bus Counter Management System ---             *\n" RESET);
    printf(BMAGENTA "**************************************************************\n" RESET);



    while (1)
    {
        printf(BOLD BCYAN "\n--- Choose your option ---\n" RESET);

        printf("1. Book Ticket\n");
        printf("2. View Passengers\n");
        printf("3. Cancel Ticket\n");
        printf("4. Cancel History\n");
        printf("5. Exit\n");

        printf(YELLOW "Enter choice: " RESET);
        scanf("%d", &choice);

        printf("\n");

        switch (choice)
        {
        case 1:
            printf(CYAN "Enter name: " RESET);
            scanf(" %49[^\n]", name);
            printf("\n");

            bookTicket(name);
            break;

        case 2:
            viewPassengers();
            break;

        case 3:
            printf(CYAN "Enter seat number to cancel: " RESET);
            scanf("%d", &seat);
            printf("\n");

            cancelTicket(seat);
            break;

        case 4:
            viewStack();
            break;

        case 5:
            printf(GREEN "Thank you for using Bus Counter System\n" RESET);
            exit(0);

        default:
            printf(BRED "Invalid choice\n" RESET);
        }
    }

    return 0;
}