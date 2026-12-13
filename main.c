#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STUDENTS 20
#define GRADES_PER_STUDENT 3
#define MAX_NAME_LENGTH 50
#define INPUT_LENGTH 128
typedef struct{
	char name[MAX_NAME_LENGTH];
	float grades[GRADES_PER_STUDENT];
	float average;
}Student;
int read_line(const char*prompt,char*buffer,size_t size){
	int character;
	printf("%s",prompt);
	if(fgets(buffer,(int)size,stdin)==NULL){
		return 0;
	}
	size_t length=strlen(buffer);
	if(length>0&&buffer[length-1]=='\n'){
		buffer[length-1]='\0';
	}
	else if(!feof(stdin)){
		while((character=getchar())!='\n'&&character!=EOF){
		}
		return -1;
	}
	return 1;
}
int read_integer(const char*prompt,int minimum,int maximum,int*value){
	char input[INPUT_LENGTH];
	char*end;
	long number;
	while(1){
		int result=read_line(prompt,input,sizeof(input));
		if(result==0){
			return 0;
		}
		if(result==-1){
			printf("Input is too long. Please try again.\n");
			continue;
		}
		errno=0;
		number=strtol(input,&end,10);
		while(isspace((unsigned char)*end)){
			end++;
		}
		if(input==end||errno==ERANGE||*end!='\0'||
		   number<minimum||number>maximum){
			printf("Enter a whole number between %d and %d.\n",minimum,maximum);
			continue;
		}
		*value=(int)number;
		return 1;
	}
}
int read_grade(const char*prompt,float*grade){
	char input[INPUT_LENGTH];
	char*end;
	float number;
	while(1){
		int result=read_line(prompt,input,sizeof(input));
		if(result==0){
			return 0;
		}
		if(result==-1){
			printf("Input is too long. Please try again.\n");
			continue;
		}
		errno=0;
		number=strtof(input,&end);
		while(isspace((unsigned char)*end)){
			end++;
		}
		if(input==end||errno==ERANGE||*end!='\0'||
		   !isfinite(number)||number<0||number>20){
			printf("Enter a grade between 0 and 20.\n");
			continue;
		}
		*grade=number;
		return 1;
	}
}
int read_student_name(char*name,size_t name_size){
	char input[INPUT_LENGTH];
	while(1){
		int result=read_line("Student name: ",input,sizeof(input));
		if(result==0){
			return 0;
		}
		if(result==-1){
			printf("Name is too long. Please try again.\n");
			continue;
		}
		size_t length=strlen(input);
		if(length==0){
			printf("Name cannot be empty.\n");
			continue;
		}
		if(length>=name_size){
			printf("Name must be shorter than %zu characters.\n",name_size);
			continue;
		}
		memcpy(name,input,length+1);
		return 1;
	}
}
float calculate_average(const float grades[]){
	float total=0;
	for(int i=0;i<GRADES_PER_STUDENT;i++){
		total+=grades[i];
	}
	return total/GRADES_PER_STUDENT;
}
const char*get_assessment(float average){
	if(average>=18){
		return "Excellent";
	}
	else if(average>=15){
		return "Good";
	}
	return "Could be better";
}
void print_report(const Student students[],int student_count,float class_average){
	printf("\nStudent results:\n");
	printf("%-4s %-20s %8s %8s %8s %10s\n","No.","Name","Grade 1","Grade 2","Grade 3","Average");
	for(int i=0;i<student_count;i++){
		printf("%-4d %-20s %8.2f %8.2f %8.2f %10.2f\n",i+1,students[i].name,students[i].grades[0],students[i].grades[1],students[i].grades[2],students[i].average);
	}
	printf("\nClass average: %.2f\n",class_average);
	printf("Class assessment: %s\n",get_assessment(class_average));
}
int main(){
	Student students[MAX_STUDENTS];
	int student_count;
	float total_averages=0;
	if(!read_integer("How many students? ",1,MAX_STUDENTS,&student_count)){
		printf("\nInput ended.\n");
		return 0;
	}
	for(int i=0;i<student_count;i++){
		char prompt[40];
		printf("\nStudent %d\n",i+1);
		if(!read_student_name(students[i].name,sizeof(students[i].name))){
			printf("\nInput ended.\n");
			return 0;
		}
		for(int j=0;j<GRADES_PER_STUDENT;j++){
			snprintf(prompt,sizeof(prompt),"Grade %d (0 to 20): ",j+1);
			if(!read_grade(prompt,&students[i].grades[j])){
				printf("\nInput ended.\n");
				return 0;
			}
		}
		students[i].average=calculate_average(students[i].grades);
		total_averages+=students[i].average;
	}
	float class_average=total_averages/student_count;
	print_report(students,student_count,class_average);
	return 0;
}
