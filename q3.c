#include <stdio.h>
#include <string.h>

struct Employee {
    char id[8];
    char name[20];
    char designation[20];
    int salary;
};


//struct Employee array[10] ;

void stripLine(char arr[]){
    int len = strlen(arr);
    if(len>0 && arr[len-1] == '\n'){
        arr[len-1] = '\0';
    }
}
void readData(struct Employee arr[], int n){
    int i = 0;
    for(i;i<n;i++){
        printf("Enter id: ");
        fgets(arr[i].id,20,stdin);
        stripLine(arr[i].id);

        printf("Enter name: ");
        fgets(arr[i].name,20,stdin);
        stripLine(arr[i].name);

        printf("Enter designation: ");
        fgets(arr[i].designation,20,stdin);
        stripLine(arr[i].designation);

        printf("Enter the salary: ");
        scanf("%d",&arr[i].salary);
        getchar();
    }
}

void displayData(struct Employee* array, int n){
    int i =0;
    
    printf("\n\n========================= EMPLOYEE RECORDS =========================");
    printf("\nID      | Name                | Designation         | Salary");
    printf("\n--------|---------------------|---------------------|---------"); // Added Separator
    for(i;i<n;i++){
       printf("\n%-7s | %-19s | %-19s | %d\n", 
               array[i].id, array[i].name, array[i].designation, array[i].salary);
    }
}

void highestSalary(struct Employee array[],int n){
    int i=1,max = array[0].salary,index=0;
    for(i;i<n;i++){
        if(array[i].salary > max){
            max = array[i].salary;
            index = i;
        }
    }
    printf("-------- Highest Salary ----------\n");
    printf("Id: %s\n",array[index].id);
    printf("Name: %s\n",array[index].name);
    printf("Designation: %s\n",array[index].designation);
    printf("Salary: %d\n",array[index].salary);
}

int searchEmployee(struct Employee arr[],int n){
    int i=0,choice;
    char name[20], id[8];
    printf("Will you enter ID -(1), or Name(2): ");
    scanf("%d",&choice);
    getchar();
    switch (choice)
    {
    case 1:
        printf("Enter the name(case-sensitive): ");
        fgets(name,20,stdin);
        stripLine(name);
        for(i;i<n;i++){
            if(strcmp(arr[i].name,name) == 0){
                printf("Employee Found!!\n");
                return i;
            }
        }
        break;
    case 2:
        printf("Enter the ID: ");
        fgets(id,8,stdin);
        stripLine(id);        
        for(i;i<n;i++){
            if(strcmp(arr[i].id,id) == 0){
                printf("Employee Found!!\n");
                return i;
            }
        }
        break;
        default:
            printf("Invalid Input!\n");
            return -1;

    }
    return -1;

}


int main(){
    struct Employee array[5];
    int n = 2;

    readData(array,n);
    displayData(array,n);
    highestSalary(array,n);
    int search_result = searchEmployee(array, n);
    if (search_result != -1) {
        printf("\nID:%s\nName: %s\nDesignation: %s\nSalary: %d\n",array[search_result].id,array[search_result].name,array[search_result].designation,array[search_result].salary);
    } 
    
    return 0;
}


