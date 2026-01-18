// #include <stdio.h>

// int main() {

//     int arr[10] ={ 10,20,30,40,50 };
//     int count=sizeof(arr)/sizeof(arr[0]);
// for(int i= count-1;i>=0;i--){
//     arr[i]=arr[i-1];
// }
// arr[0]=5;
// for(int i=0;i<count;i++){
//     printf("%d\n",arr[i]);

// }


//     return 0;
// }



// #include<stdio.h>
// int main(){

// int arr[10] ={ 10,20,30,40,50 };    
// int count=sizeof(arr)/sizeof(arr[0]);
// arr[count-1]=5;
// for(int i=0;i<count;i++){
//         printf("%d\n",arr[i]);}

//     return 0;
// }






// #include<stdio.h>
// int main(){

// int arr[10] ={ 10,20,30,40,50,60,70,80 };    
// int count=sizeof(arr)/sizeof(arr[0]);

// for(int i= count;i>=5;i--){
//     arr[i]=arr[i-1];
// }
// arr[5]=55;
// for(int i=0;i<count;i++){
//     printf("%d\n",arr[i]);

// }

        
//     return 0;
// }



// #include<stdio.h>
// int main(){
// int even=0,odd=0;
//    int arr[5]={10,4,5,6,7};

//     for(int i=0;i<=4;i++){
//         if(arr[i]%2==0){
// even=arr[i]+even;

//         }else{
//             odd=odd+arr[i];
//         }
//     }printf("%d and %d",even,odd);
//    return 0;
// }





// #include<stdio.h>
// int main(){

    // char arr[100];
    // printf("enter name : ");
    // scanf("%s",arr);
    // printf("hello %s",arr);

//    return 0;
// }





// #include<stdio.h>
// int main(){

//         char arr[100];
//     printf("enter name : ");
//     scanf("%s",arr);
 
//     for(int i=0;i<=4;i++){
//         printf("%s\n",arr);
//     }


//    return 0;
// }


 
// #include<stdio.h>
// #include<string.h>
// int main(){

//     char arr[100];

//     printf("enter name : ");
//     scanf("%s",arr);
//     printf("%d",strlen(arr));



//    return 0;
// }




// #include<stdio.h>
// #include<string.h>
// #include<ctype.h>
// int main(){

//     char a='N';
//     printf("%c",tolower(a));

//    return 0;
// }


// #include<stdio.h>

// int main(){

//     int arr[3][3];
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of array : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");

// }
//    return 0;
// }




// #include<stdio.h>

// int main(){

//     int arr[3][5];
//     for(int i=0;i<3;i++){
//         for(int j=0;j<5;j++){
//             printf("enter the value of subject%d of student %d: ",++j,++i);
//                j--;
//                i--;

//             scanf("%d",&arr[i][j]);
//         }
//     }
//     for(int i=0;i<3;i++){
//         for(int j=0;j<5;j++){
//             printf("%d ",arr[i][j]);
//         }printf("\n");
//     }

//    return 0;
// }




// #include<stdio.h>

// int main(){
// int arr[]={1,2,3,4,5};
// int arry[5];
// for(int i=0;i<5;i++){
//     printf("%d",arr[i]);
// }

//     printf("\n");for(int i=4,j=0;i>=0 && j<5;i--,j++){
//     arry[j]=arr[i];
// printf("%d",arry[j]);
// }
//    return 0;
// }


// #include<stdio.h>
// int main(){

// int arr[5];
// int largest=0;
// for(int i=0;i<5;i++){
//     printf("enter number : ");
//     scanf("%d",&arr[i]);

// }for(int i=0;i<5;i++){
//     if(arr[i]>largest){
//         largest=arr[i];
//     }
// }
// printf("%d",largest);
//    return 0;
// }


// #include<stdio.h>

// int main(){

//     int arr[3][3];
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
    
// }printf("Transpose of matrix will be : %d",arr[0][0]+arr[1][1]+arr[2][2]);

//    return 0;
// }

// #include<stdio.h>

// int main(){

//     int arr[3][3];
    
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
    
// }for(int i=0;i<3;i++){
//     int sumi;
//     for(int j=0;j<3;j++){
        
//         sumi=arr[i][j]+sumi;
    
//     }
//     printf("sum of %d row is : %d",i+1,sumi);
//     printf("\n");
//     sumi=0;
// }
// for(int i=0;i<3;i++){
//     int sumi;
//     for(int j=0;j<3;j++){
        
//         sumi=arr[i][j]+sumi;
    
//     }
//     printf("sum of %d column is : %d",i+1,sumi);
//     printf("\n");
//     sumi=0;
// }



//    return 0;
// }



// #include<stdio.h>

// int main(){

//     int arr[3][3];
//      for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
//     }printf("1st diagonal is : %d %d %d",arr[0][0],arr[1][1],arr[2][2]);
//     printf("\n");
//     printf("sum of 1st diaognal is  : %d",arr[0][0]+arr[1][1]+arr[2][2]);printf("\n");
//     printf("2nd diagonal is : %d %d %d",arr[0][2],arr[1][1],arr[2][0]);printf("\n");
// printf("sum of 2nd diaognal is  : %d",arr[0][2]+arr[1][1]+arr[2][0]);

//    return 0;
// }


// #include<stdio.h>

// int main(){

//     int arr[3][3];
//      for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
//     }
//     for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         if(i<=j){
//             printf("%d ",arr[i][j]);
//         }else{
//             printf("0 ");
//         }
//     }printf("\n");
// }

// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
//     }
//     for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         if(j<=i){
//             printf("%d ",arr[i][j]);
//         }else{
//             printf("0 ");
//         }
//     }printf("\n");
// }
//    return 0;
// }




// #include<stdio.h>

// int main(){

//     int arr[3][3];
//      for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
// printf("%d ",arr[i][j]);

//     }printf("\n");
//     } 
//    for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
        
//             if(arr[i][j]==1){
        
//             }
//         }
//     }
//    return 0;
// }



// #include<stdio.h>

// int main(){

//     int arr[3][3];
//      for(int i=0;i<3;i++){
//     for(int j=0;j<3;j++){
//         printf("enter the value of matrix : ");
//         scanf("%d",&arr[i][j]);
//     }
// }
// for(int i=0;i<3;i++){
//     printf("%d",arr[i][i]);
// }
//    return 0;
// }




// #include<stdio.h>

// int main(){

//  char arr[100];
//  fgets(arr,100,stdin);
//  puts(arr);
//   fgets(arr,100,stdin);
//  puts(arr);
//    return 0;
// }




// #include <stdio.h>
// void profile(int L,int N,int W[],int H[]){
// for(int i=0;i<N;i++){
// 	if(W[i]<L||H[i]<L){
// 		printf("UPLOAD ANOTHER\n");
// 	}else if(W[i]==L && H[i]==L){
// 		printf("ACCEPTED\n");
// 	}else{
// 		printf("CROP IT\n");
// 	}
// }
// }
// int main(){
// 	int L,N;
// scanf("%d",&L);
// scanf("%d",&N);
// int W[N];
// int H[N];
// for(int i=0,i<N;i++){
// 	scanf("%d",&W[i]);
// 	scanf("%d",&H[i]);
// 	}
// profile(L,N,W,H);
// return 0;
// }

