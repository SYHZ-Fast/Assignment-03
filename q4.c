#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int id;
    int popularity;
}Liabrary;
int length = 0;
int findId( Liabrary* book,int x){
    for (int i = 0;i<length;i++){
        if(book[i].id == x){
            return i;
        }
    }
    return -1;
}


void addBook( Liabrary arr[],int n,int x, int y){
    int index = findId(arr,x);
    int i ;
    if(index != -1){
        arr[index].popularity = y;
        Liabrary temp = arr[i]; 
        for(i = index;i<length-1;i++){
            arr[i] = arr[i+1]; 
        }
        arr[i] = temp;
    }
    else{
        if(length != n){
            arr[length].id = x;
            arr[length].popularity = y; 
            length ++;
        }
        else{
            for(i=0;i<length-1;i++ ){
                arr[i] = arr[i+1];
            }
            arr[length-1].id = x;
            arr[length-1].popularity = y;
        }

    }

}

int access(Liabrary* arr,int x){
    int i = findId(arr,x);
    if(i == -1){
        return -1;
    }
    Liabrary temp = arr[i];
    for(i = 0;i<length-1;i++){
        arr[i] = arr[i+1];
    }
    arr[i] = temp;
    return arr[i].popularity;
}

int main(){
    
    int n,operations,choice,id,popularity;
    
    scanf("%d %d",&n,&operations);
    Liabrary* arr = (Liabrary*) malloc(sizeof(Liabrary) * n);
    for(int i = 0; i<operations; i++){
        printf("Enter choice- ADD(1); ACCESS(2)");
        scanf("%d",&choice);
        switch (choice){
            case 1:
                scanf("%d %d",&id,&popularity);
                addBook(arr,n,id,popularity);
                break;
            case 2:
                scanf("%d",&id);
                printf("%d\n",access(arr,id));
                break;
            default:
                printf("Invalid input!\n");
        }
        
    }
    

}