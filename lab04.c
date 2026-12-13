 #include <stdio.h>
 #include <stdlib.h>
 #include "constants.h"

struct q
{
    char equation[16];
    int answer;
};

struct result {
    struct q question;
    int user_answer;
};

struct q gen_equ(int c) {
    int n1, n2, sum;
    struct q question;

    char op;
    if (c < 0) {
        op = '+';
        n1 = rand() % 100;
        n2 = rand() % ( 100 - n1);
        sum = n1 + n2;
    } else {
        op = '-';
        n1 = rand() % 100;
        n2 = rand() % (n1);
        sum = n1 - n2;
    }

    snprintf(
        question.equation,
        sizeof(question.equation),
        "%d %c %d", n1, op, n2
    );
    question.answer = sum;

    return question;
}

int mode_switch(int mode)
{
    switch (mode)
    {
        case 1: return 1;
        case 2: return -1;
        case 3: return (rand() % 2 == 0) ? 1 : -1;
        default: return 0;
    }
}

void menu(char (*arr)[30], int n) {

    for ( int i = 0; i < n; i++) {
        printf("\t%d.\t%s\n", i + 1, arr[i]);
    }
}

struct result *test(int n, int mode_input, int menu_input) {
    int i = 0;
    int answer_input;
    struct result *results = malloc(n * sizeof(struct result));
    if (results == NULL) {
        return NULL;
    }
    
    while (i < n) {
        int c = mode_switch(mode_input);
        struct q question;
        question = gen_equ(c);
        do
        {   
            printf("%s?\n", question.equation);
            scanf("%d", &answer_input);
            if (menu_input <= 1) {
                char *response = (answer_input == question.answer) ? AFFIRMATIONS[0] : ENCOURAGEMENTS[0];
                printf("%s\n", response);
            }
            
        } while (menu_input <= 1 && answer_input != question.answer);
        results[i] = (struct result){
            .question = question,
            .user_answer = answer_input
        };
        i++;
    }   

    return results;
}

int main() {
    int menu_input, mode_input;
    menu_input = mode_input = 0;
    char name[30]; 
    struct result *results;
    int menu_size = sizeof(MENU) / sizeof(MENU[0]);
    int mode_size = sizeof(MODE) / sizeof(MODE[0]);


    printf("Enter your name: \n");
    scanf("%29s", name);
    printf("Welcome, %s!\n", name);
    while (menu_input != 3) {
        menu(MENU, menu_size);
        scanf("%d", &menu_input);
        menu(MODE, mode_size);
        scanf("%d", &mode_input);
        if ( menu_input == 1) {
            results = test(10, mode_input, menu_input);           
        } else {
            results = test(15, mode_input, menu_input);
            printf("NR\tQuestion\tCorrect answer\tYour answer\n");
            for (size_t i = 0; i < 15; i++)
            {
               printf("%zu\t%s\t\t%d\t\t%d\n", 
                i + 1, 
                results[i].question.equation, 
                results[i].question.answer, 
                results[i].user_answer);
            }
            
        }
        free(results);
        results = NULL;              
    }   
    return 0;
 }