#include <stdlib.h>
#include <stdio.h>

// Stack structure
struct stack {
    int *data;
    int height;
    int capacity;
};

// Create an empty stack with capacity 2
struct stack *stack_alloc(void) {
    struct stack *s = malloc(sizeof(struct stack));
    if (s == NULL) {
        return NULL;
    }
    
    s->data = malloc(2 * sizeof(int));
    if (s->data == NULL) {
        free(s);
        return NULL;
    }
    
    s->height = 0;
    s->capacity = 2;
    return s;
}

int stack_height(struct stack *s) {
    return s->height;
}

int stack_capacity(struct stack *s) {
    return s->capacity;
}

void stack_print(struct stack *s) {
    for (int i = 0; i < s->height; i++) {
        printf("%d ", s->data[i]);
    }
    printf(". \n"); 
}

int resizing(struct stack *s, int UpDown){
    int new_capacity;
   if(UpDown==1){
        new_capacity = s->capacity / 2;
   }else{
        new_capacity = s->capacity * 2;
   }
    
        int *new_data = malloc(new_capacity * sizeof(int));
        if (new_data == NULL) {
    return -1;
}
      
        printf("\n Stack has been resized. \n"); 
    
     for (int i = 0; i < s->height; i++) {
            new_data[i] = s->data[i];
        }

        free(s->data);


           s->data = new_data;

           s->capacity = new_capacity;
           return 0;
    }


int stack_push(struct stack *s, int x) {
    if (s->height >= s->capacity) {
      if (resizing(s, 2) == -1) {
        return -1;
    }
    }
    s->data[s->height] = x;
    s->height++;
    return 0;
}



// Pop WITHOUT resizing
int stack_pop(struct stack *s, int *dst) {
    if (s->height == 0) {
        return -1;
    }
    if(s->height <=  s->capacity/4 && s->capacity > 2 ){
        resizing(s,1);
    }
    s->height--;
    *dst = s->data[s->height];
    return 0;
}

void stack_free(struct stack *s) {
    if (s != NULL) {
        free(s->data);
        free(s);
    }
}

// Test program
int main(void) {
    printf("=== Testing Basic Stack ===\n\n");
    
    struct stack *s = stack_alloc();
    if (s == NULL) {
        printf("Failed to allocate stack\n");
        return 1;
    }
    
    printf("Initial: capacity=%d, height=%d\n", 
           stack_capacity(s), stack_height(s));
    
    // Push some values
    printf("\nPushing 37...\n");
    stack_push(s, 37);
    stack_print(s);
    
    printf("Pushing 42...\n");
    stack_push(s, 42);
    stack_print(s);
    
  
    
    // Pop values
    int value;
    printf("\nPopping...\n");
    stack_pop(s, &value);
    printf("Popped: %d\n", value);
        printf("Stack is now :");
        stack_print(s);
    stack_push(s, 69);
     
   printf("\n 69 is now pushed \n");
   printf("Stack is now : ");
    stack_print(s);
 stack_push(s, 99);
 printf("\n 99 is now pushed \n");
 stack_print(s);
  stack_push(s, 113);
  stack_push(s, 113);
  stack_push(s, 113);
  stack_push(s, 113);
  stack_push(s, 113);
    


  printf("\n 112 is now pushed \n");
stack_print(s);

  stack_pop(s, &value);
    stack_pop(s, &value);
      stack_pop(s, &value);
      stack_pop(s, &value);
      stack_pop(s, &value);
      stack_pop(s, &value);
      stack_pop(s, &value);
      stack_pop(s, &value);
    
        
    
      
      stack_print(s);

       stack_push(s, 1);
        stack_push(s, 2);
              stack_push(s, 3);
              stack_print(s);
              stack_push(s, 4);
              stack_print(s);
              stack_push(s, 5);
            stack_print(s);

               stack_pop(s, &value);
                stack_pop(s, &value);
                 stack_pop(s, &value);
                  stack_pop(s, &value);
               
        stack_print(s);
        stack_pop(s, &value);
          stack_print(s);
             
            
    
    stack_free(s);
    printf("\nDone!!\n");
    
    return 0;
}