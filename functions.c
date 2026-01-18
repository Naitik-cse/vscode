// #include<stdio.h>

// void number(int x){
//     int fact=1;
//  for(int i=1;i<=x;i++){
// fact=fact*i;

//  }printf("%d\n",fact);
  
// }

// int main(){

// int x;
// printf("enter value : ");
// scanf("%d",&x);
// number(x);
 
//     return 0;
// }


// #include<stdio.h>
// void swap(int *x,int *y,int a,int b){
// *x=b;
// *y=a;
// }
// int main(){
//  int a=10;
// int b=30;

// swap(&a,&b,a,b);
// printf("a is %d\n",a);
// printf("b is %d",b);

//     return 0;
// }


// #include<stdio.h>
// void swap(int *x,int *y,int *z,int a,int b,int c){
// *x=c;
// *y=a;
// *z=b;

// }
// int main(){
//  int a=10;
// int b=20;
// int c=30;

// swap(&a,&b,&c,a,b,c);
// printf("a is %d\n",a);
// printf("b is %d\n",b);
// printf("c is %d",c);
//     return 0;
// }


// #include<stdio.h>
// void sum(int *x,int s){
//     int sum=0;
// for(int i=0;i<s;i++){
//     sum=sum+*(x+i);
// }
// printf("%d\n",sum);
// }
// int main(){

// int arr[]={1,2,3,4,5};
// int arrsize=sizeof(arr)/sizeof(arr[0]);
// sum(arr,arrsize);


//     return 0;
// }


// #include<stdio.h>
// void sum(int *x,int s){
//     int sum=0;
// for(int i=0;i<s;i++){
//     if(*(x+i)>sum){
//         sum=*(x+i);
//     }
// }
// printf("%d\n",sum);
// }
// int main(){

// int arr[]={1,2,6,4,5};
// int arrsize=sizeof(arr)/sizeof(arr[0]);
// sum(arr,arrsize);
//     return 0;
// }







// #include<stdio.h>

// void count(int *x,int s){
//     int e=0,o=0;
//     for(int i=0;i<s;i++){
//     if(*(x+i)%2==0){
// e++;
//     }else{o++;}
//     }
//     printf("even are %d\n",e);\
//       printf("odd are %d\n",o);

// }

// int main(){
// int arr[]={1,2,3,4,5,6,7};
// int size=sizeof(arr)/sizeof(arr[0]);
// count(arr,size);
//     return 0;
// }



// #include<stdio.h>

// void rev(int *x,int s){
// for(int i=0;i<s/2;i++){
//     int temp=*(x+i);
//     *(x+i)= *(x+s-i-1);
//   *(x+s-i-1)=temp;

// }
// for(int i=0;i<s;i++){
//     printf("%d\n",*(x+i));
// }
// }

// int main(){
// int arr[]={1,2,3,4,5,6};
// int size=sizeof(arr)/sizeof(arr[0]);
// rev(arr,size);
//     return 0;
// }



// #include<stdio.h>
// void copy(int *x,int s,int *y,int d){
// for(int i=s;i<s+d;i++){
//     for(int j=0;j<d;j++){
//         if((i-j)==s){
//     *(y+i)=*(x+j);
//         }
//     }                                             //arr[s+j]=arr2[j] is better apporch here;
// }
// for(int i=0;i<s+d;i++){
//  printf("%d\n",*(y+i));}
// }

// int main(){

// int arr1[]={1,2,3,4,5};
// int arr2[]={6,7,8,9,10};
// int size1=sizeof(arr1)/sizeof(arr1[0]);
// int size2=sizeof(arr2)/sizeof(arr2[0]);
// copy(arr1,size1,arr2,size2);


//     return 0;
// }


// #include<stdio.h>

// void copy(int *x,int s,int *y){
// for(int i=0;i<s;i++){
//     *(y+i)=*(x+i);  
// }
// for(int i=0;i<s;i++){
//  printf("%d\n",*(y+i));}
// }
// int main(){

// int arr1[]={1,2,3,4,5};
// int size1=sizeof(arr1)/sizeof(arr1[0]);
// int arr2[size1];

// copy(arr1,size1,arr2);

//     return 0;
// }


