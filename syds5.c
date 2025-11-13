/*has students club named pinncle. students of sy,ty,fy of departments can be granted membership.
one may cancel the membership .( ˘︹˘ )
 first node is reserved for president and last for secretary
 write a program to maintain the club member info in a single link list. (store student prn and name)*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    int prn;
    char name[50];
    struct node *next;
};

struct node *head;
struct node *head2;


void create(struct node **head)
{
    struct node *temp;
    char choice;
    
    *head = (struct node *)malloc(sizeof(struct node));
    (*head)->next = NULL;

    temp = *head;

    do
    {
        struct node *curr = (struct node *)malloc(sizeof(struct node));
        
        if (curr == NULL) {
            printf("Memory allocation failed!\n");
            break;
        }

        printf("\nEnter student PRN: ");
        scanf("%d", &curr->prn);
        printf("Enter student Name: ");
        scanf(" %[^\n]s", curr->name);

        curr->next = NULL;

        temp->next = curr;

        temp = curr;

        printf("Do you want to add another member? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
}

int len(struct node *head)
{
    int i = 0;
    struct node *curr = head->next;

    while (curr != NULL)
    {
        i++;
        curr = curr->next;
    }
    return i;
}

void Insertbypos(struct node *head)
{
    int i = 1;
    struct node *curr = head;
    int pos;

    printf("\nEnter the position to insert: ");
    scanf("%d", &pos);

    int k = len(head);
    if (pos > k + 1)
    {
        printf("Error: Data can't be inserted.\n");
        return;
    }

    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    if (newnode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter student PRN to insert: ");
    scanf("%d", &newnode->prn);
    printf("Enter student Name to insert: ");
    scanf(" %[^\n]s", newnode->name);

    if (pos == 1)
    {
        newnode->next = head->next;
        head->next = newnode;
    }
    else
    {
        while (i < pos)
        {
            curr = curr->next;
            i++;
        }
        newnode->next = curr->next;
        curr->next = newnode;
    }
    printf("Member added successfully.\n");
}

void delpos(struct node *head)
{
    int pos;
    printf("\nEnter position to delete: ");
    scanf("%d", &pos);

    struct node *prev = head;
    struct node *curr = head->next;
    int ctr = 1;
    int k = len(head);

    if (k < pos || pos == 0)
    {
        printf("Error: Data can't be deleted.\n");
        return;
    }
    
    if (pos == 1) {
        head->next = curr->next;
        free(curr);
    } else {
        while (ctr < pos)
        {
            prev = curr;
            curr = curr->next;
            ctr++;
        }
        struct node *temp = curr;
        prev->next = curr->next;
        curr->next = NULL;
        free(temp);
    }
    printf("Member deleted successfully.╯︿╰\n");
}

void sort(struct node *head)
{
    int i, j;
    int len_val = len(head);
    
    if (len_val <= 1) {
        return;
    }

    for (i = 0; i < len_val - 1; i++) {
        struct node *prev = head;
        struct node *curr = head->next;

        for (j = 0; j < len_val - i - 1; j++) {
            if (curr != NULL && curr->next != NULL && curr->prn > curr->next->prn) {
                struct node *temp = curr->next;
                
                prev->next = temp;
                curr->next = temp->next;
                temp->next = curr;
                
                prev = temp;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
    }
    printf("List sorted successfully.\n");
}
void reverse(struct node *head)
{
    struct node *prev = NULL;
    struct node *curr = head->next;
    struct node *future;

    while (curr != NULL)
    {
        future = curr->next;
        curr->next = prev;
        prev = curr;
        curr = future;
    }
    head->next = prev;
    printf("List reversed successfully.\n");
}


void display(struct node *head)
{
    if (head->next == NULL)
    {
        printf("\nList is empty.\n");
    }
    else
    {
        printf("\n--- Pinnacle Club Members ---\n");
        struct node *curr = head->next;
        int i = 1;
        while (curr != NULL)
        {
            printf("%d. PRN: %d, Name: %s\n", i, curr->prn, curr->name);
            curr = curr->next;
            i++;
        }
    }
}

void merge(struct node *head,struct node *head2)
{
    create(&head2);
    struct node *curr1 = head->next;
    struct node *curr2 = head2->next;
    struct node *temp = head;

    while (curr1 != NULL && curr2 != NULL)
    {
        if (curr1->prn < curr2->prn)
        {
            temp->next = curr1;
            temp = curr1;
            curr1 = curr1->next;
        }
        else
        {
            temp->next = curr2;
            temp = curr2;
            curr2 = curr2->next;
        }
    }

    if (curr1 == NULL)
        temp->next = curr2;
    if (curr2 == NULL)
        temp->next = curr1;

    head2->next = NULL;
    printf("Lists merged successfully.\n");
}


int main()
{
    int choice;
    
    create(&head);
    
    do
    {
        printf("\n--- Pinnacle Club Management System ---\n");
        printf("1. Add a Member\n");
        printf("2. Delete a Member\n");
        printf("3. Display Members\n");
        printf("4. Get Member Count\n");
        printf("5. Reverse Member List \n");
        printf("6. Sort Members by PRN\n");
        printf("7. Merge Two Lists\n"); 
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice)
        {
            case 1:
                Insertbypos(head);
                break;
            case 2:
                delpos(head);
                break;
            case 3:
                display(head);
                break;
            case 4:
                printf("\nTotal Members: %d\n", len(head));
                break;
            case 5:
                reverse(head);
                display(head);
                break;
            case 6:
                sort(head);
                display(head);
                break;
            case 7:
                merge(head, head2);
                display(head);
                break;
            case 0:
                printf("Exiting program. Goodbye!o(*￣▽￣*)ブ\n");
                break;
            default:
                printf("Invalid choice(* ￣︿￣). Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
