#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50   // for queue & stack size

//--------------------------------
// Linked List for Users
//--------------------------------
struct User {
    int id;
    char name[50];
    struct User *next;
};

struct User* createUser(int id, char name[]) {
    struct User* newnode = (struct User*)malloc(sizeof(struct User));
    newnode->id = id;
    strcpy(newnode->name, name);
    newnode->next = NULL;
    return newnode;
}

void printUsers(struct User *head) {
    printf("\nUser List:\n");
    while(head != NULL) {
        printf("ID: %d, Name: %s\n", head->id, head->name);
        head = head->next;
    }
}

//--------------------------------
// BST for Profiles
//--------------------------------
struct Profile {
    int id;
    char bio[100];
    struct Profile* left;
    struct Profile* right;
};

struct Profile* getNewProfile(int id, char bio[]) {
    struct Profile* newnode = (struct Profile*)malloc(sizeof(struct Profile));
    newnode->id = id;
    strcpy(newnode->bio, bio);
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct Profile* InsertProfile(struct Profile* root, int id, char bio[]) {
    if(root == NULL) {
        root = getNewProfile(id, bio);
    }
    else if(id <= root->id) {
        root->left = InsertProfile(root->left, id, bio);
    }
    else {
        root->right = InsertProfile(root->right, id, bio);
    }
    return root;
}

void SearchProfile(struct Profile* root, int id) {
    if(root == NULL) {
        printf("Profile not found!\n");
        return;
    }
    if(root->id == id) {
        printf("Profile Found → ID: %d, Bio: %s\n", root->id, root->bio);
    }
    else if(id < root->id) {
        SearchProfile(root->left, id);
    }
    else {
        SearchProfile(root->right, id);
    }
}

//--------------------------------
// Queue for Friend Requests & Messages
//--------------------------------
int front = -1, rear = -1;
char queue[MAX][100];

void enqueue(char data[]) {
    if(rear == MAX - 1) {
        printf("Queue Overflow!\n");
    }
    else if(front == -1 && rear == -1) {
        front = rear = 0;
        strcpy(queue[rear], data);
    }
    else {
        rear++;
        strcpy(queue[rear], data);
    }
}

void dequeue() {
    if(front == -1 && rear == -1) {
        printf("Queue Empty!\n");
    }
    else if(front == rear) {
        printf("Dequeued: %s\n", queue[front]);
        front = rear = -1;
    }
    else {
        printf("Dequeued: %s\n", queue[front]);
        front++;
    }
}

void displayQueue() {
    if(front == -1 && rear == -1) {
        printf("Queue Empty!\n");
    }
    else {
        printf("\nQueue Contents:\n");
        for(int i = front; i <= rear; i++) {
            printf("%s\n", queue[i]);
        }
    }
}

//--------------------------------
// Stack for Undo Operations
//--------------------------------
int top = -1;
char stack[MAX][100];

void push(char action[]) {
    if(top == MAX - 1) {
        printf("Stack Overflow!\n");
    }
    else {
        top++;
        strcpy(stack[top], action);
    }
}

void pop() {
    if(top == -1) {
        printf("Nothing to undo!\n");
    }
    else {
        printf("Undo Action: %s\n", stack[top]);
        top--;
    }
}

//--------------------------------
// Main Program
//--------------------------------
int main() {
    struct User *head = NULL, *temp = NULL, *newnode;
    struct Profile *root = NULL;

    int choice, id, n;
    char name[50], bio[100], action[100], msg[100];

    printf("ID: 2024-1-60-115\n");
    printf("ID: 2023-2-60-071\n");
    printf("ID: 2023-3-60-534,\n");

    printf("=== Social Media Network Simulator ===\n");

    while(1) {
        printf("\nMenu:\n");
        printf("1. Add User\n");
        printf("2. Show Users\n");
        printf("3. Add Profile\n");
        printf("4. Search Profile\n");
        printf("5. Send Friend Request / Message\n");
        printf("6. Show Queue\n");
        printf("7. Dequeue Request/Message\n");
        printf("8. Undo Last Action\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            printf("Enter User ID: ");
            scanf("%d", &id);
            printf("Enter User Name: ");
            scanf("%s", name);

            newnode = createUser(id, name);
            if(head == NULL) {
                head = newnode;
                temp = newnode;
            }
            else {
                temp->next = newnode;
                temp = newnode;
            }

            sprintf(action, "Added User %s", name);
            push(action);
        }
        else if(choice == 2) {
            printUsers(head);
        }
        else if(choice == 3) {
            printf("Enter Profile ID: ");
            scanf("%d", &id);
            printf("Enter Bio: ");
            scanf(" %[^\n]", bio); // take full line

            root = InsertProfile(root, id, bio);

            sprintf(action, "Added Profile ID %d", id);
            push(action);
        }
        else if(choice == 4) {
            printf("Enter Profile ID to Search: ");
            scanf("%d", &id);
            SearchProfile(root, id);
        }
        else if(choice == 5) {
            printf("Enter message/request: ");
            scanf(" %[^\n]", msg);
            enqueue(msg);

            sprintf(action, "Enqueued: %s", msg);
            push(action);
        }
        else if(choice == 6) {
            displayQueue();
        }
        else if(choice == 7) {
            dequeue();
        }
        else if(choice == 8) {
            pop();
        }
        else if(choice == 9) {
            printf("Exiting program...\n");
            break;
        }
        else {
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}

