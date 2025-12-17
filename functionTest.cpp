#include <stdio.h>
#include <iostream>
#include <cstring>
int a = 4;

int f(int n)
{
    int t = 0;
    static int a = 5;
    printf("before: ");
    printf("t: %d, a: %d\n", t, a);
    if (n % 2)
    {
        int a = 6;
        t += a++;
        // printf("if: %d\n", a);
    }
    else
    {
        int a = 7;
        t += a++;
        // printf("else: %d\n", a);
    }
    printf("after: ");
    printf("t: %d, a: %d\n", t, a);
    return t + a++;
}
using namespace std;
// int main(){
//     // int s = a, i = 0;
//     // for(; i < 2; i++){
//     //     s += f(i);
//     // }
//     // printf("final: %d\n", s);
//     // int i = 1;
//     // cout << "&i: "  << &i << endl;

//     // int *i_pointer = &i;
//     // int *j_pointer;
//     // j_pointer = &i;
//     // cout << "i_pointer: " << i_pointer << endl;
//     // cout << "*i_pointer: " << *i_pointer << endl;
//     // cout << "j_pointer: " << j_pointer << endl;
//     // cout << "*j_pointer: " << *j_pointer << endl;
//     void cp_string(char from[], char to[]);
//     char a[] = "I am a teacher.";
//     char b[] = "You are a student.";
//     cp_string(a,b);
//     printf("%s\n", a);
//     printf("%s\n", b);
//     return 0;
// }
// void cp_string(char from[], char to[])
// {
//     int i = 0;
//     while (from[i]!='\0')
//     {
//         to[i]=from[i];
//         i++;
//     }

//     to[i] = '\0';
// }

struct student
{
    char name[20];
    int num;
    struct student *next;
};
// 打印链表
void print_list(struct student *head)
{
    struct student *current = head;
    while (current != NULL)
    {
        printf("姓名: %s, 学号: %d\n", current->name, current->num);
        current = current->next;
    }
}
void create(student *head, char *name[], int num[])
{
    student *tail = head;
    int i = 0;

    while (i < 3)
    {
        student *temp = new student;
        if (temp == NULL)
        {
            cout << "error!" << endl;
            return;
        }

        strcpy(temp->name, name[i]);
        temp->num = num[i];
        temp->next = NULL;
        if (i == 0)
        {
            head = tail = temp;
        }
        else
        {
            tail->next = temp;
            tail = temp;
        }
        i++;
    }
    print_list(head);

    student *temp = new student;
    if (temp == NULL)
    {
        cout << "error!" << endl;
        return;
    }

    strcpy(temp->name, "赵六");
    temp->num = 12;
    temp->next = NULL;
    tail->next = temp;
    tail = temp;
    print_list(head);
}

int main()
{
    // 初始化数据
    char *mingzi[] = {"张三", "李四", "王五"};
    int haoma[] = {9, 10, 11};
    student *head = NULL;
    create(head, mingzi, haoma);
}