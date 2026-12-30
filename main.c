#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// DEFAULT VALUES TO RETURN
#define SUCCESS 0
#define EMPTY_STACK -1
#define NULL_STACK -2

// ERROR/WARNING MESSAGES
static const char malloc_err[] = "[ERROR] could not allocate memory.";
static const char null_stack[] = "[WARNING] the stack is NULL.";
static const char empty_stack[] = "[WARNING] the stack is EMPTY.";

// STRUCTS 
typedef struct {
    int       key;
    char      type[100];
} Widget;

typedef struct Node {
    Widget       widget;
    struct Node* next;
} Node;

typedef struct {
    int   size;
    Node* current;
} Stack;

// AUXILIARY FUNCTIONS
void check_memory_allocation(void* ptr)
{
    if (ptr == NULL) {
        printf("%s\n", malloc_err);
        exit(EXIT_FAILURE);
    }
}

int stack_size(Stack* stack) 
{
    if (stack == NULL) {
        printf("%s\n", null_stack);
       return NULL_STACK; 
    }
    return stack->size;
}

// STACK FUNCTIONS
int delete(Stack* stack)
{
    if (stack == NULL) {
        printf("%s\n", null_stack);
        return NULL_STACK; 
    }
    if (stack_size(stack) == 0) {
        printf("%s\n", empty_stack);
        free(stack);
        return EMPTY_STACK;
    }
    
    while(stack->current != NULL) {
        Node* temp = stack->current;
        stack->current = temp->next;
        free(temp);
    }
    free(stack);
    
    return SUCCESS;
}

int pop(Stack* stack) 
{
   if (stack == NULL) {
        printf("%s\n", null_stack);
        return NULL_STACK; 
    }
    if (stack_size(stack) == 0) {
        printf("%s\n", empty_stack);
        return EMPTY_STACK;
    }
    
    Node* temp = stack->current;
    
    if (stack_size(stack) == 1) {
        stack->current = NULL;
    } else {
        stack->current = temp->next;
    }
    free(temp);
    stack->size--;
    
    return SUCCESS;
}

int show_stack(Stack* stack)
{
    if (stack == NULL) {
        printf("%s\n", null_stack);
        return NULL_STACK; 
    }
    if (stack_size(stack) == 0) {
        printf("%s\n", empty_stack);
        return EMPTY_STACK;
    }
    
    Node* temp = stack->current;

    while(temp != NULL) {
        printf("[WIDGET] => %s\n", temp->widget.type);
        printf("[KEY] => %d\n\n", temp->widget.key);
        temp = temp->next;
    }
    return SUCCESS;
}

Widget current_widget(Stack* stack) 
{
    if (stack == NULL) {
        printf("%s\n", null_stack);
        exit(EXIT_FAILURE); 
    }
    if (stack_size(stack) == 0) {
        printf("%s\n", empty_stack);
        exit(EXIT_FAILURE);
    }
    return stack->current->widget;
}

int push(Stack* stack, Widget widget) 
{
    if (stack == NULL) {
        printf("%s\n", null_stack);
       return NULL_STACK; 
    }
    
    Node* newNode = malloc(sizeof(Node));
    
    check_memory_allocation(newNode);
    
    newNode->widget = widget;
    newNode->next = NULL;
    
    if (stack_size(stack) == 0) {
        stack->current = newNode;
    } else {
        newNode->next = stack->current;
        stack->current = newNode;
    }
    stack->size++;
    
    return SUCCESS;
}

Stack* create_stack()
{
    Stack* stack = malloc(sizeof(Stack));
    
    check_memory_allocation(stack);
    
    stack->size = 0;
    stack->current = NULL;
    
    return stack;
}

// CREATE WIDGETS SIMULATION
Widget* create_widgets(int length)
{
    Widget* widgets = malloc(length * sizeof(Widget));
    
    check_memory_allocation(widgets);
    
    int keys[] = {1, 2, 3, 4, 5};
    char types[][100] = {
        {"HomeScreen()"}, {"FeedScreen()"}, 
        {"ChatScreen()"}, {"AccountScreen()"}, 
        {"SettingsScreen()"},
    };
    
    for (int i=0; i<length; i++) {
        widgets[i].key = keys[i];
        strcpy(widgets[i].type, types[i]);
    }
    
    return widgets;
}

int main()
{
    Stack* stack = create_stack();
    
    Widget* widgets = create_widgets(5);
    
    for (int i=0; i<5; i++) {
        push(stack, widgets[i]);
    }
    
    printf("+======================================================+\n\n");
    
    printf("CURRENT WIDGET: %s\n\n", current_widget(stack).type);
    
    printf("+======================================================+\n\n");
    
    show_stack(stack);
    
    printf("+======================================================+\n\n");
    
    pop(stack);
    
    show_stack(stack);
    
    printf("+======================================================+\n\n");
    
    free(widgets);
    
    delete(stack);
    
    return 0;
}