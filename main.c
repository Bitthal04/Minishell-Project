#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

int main(){
	char input[100];
	char *args[10];
	while(1){
		printf("minishell^ ");
		fflush(stdout);

		//Taking Input
		fgets(input, sizeof(input), stdin);
		input[strcspn(input,"\n")]=0;

		//Checking if there is no input
		if(strlen(input)==0)
		continue;

		//If input is exit break the loop
		if(strcmp(input,"exit") == 0)
			break;

		int i=0;
		char *token=strtok(input," ");

		while(token!=NULL){
			args[i++]=token;
			token=strtok(NULL," ");
		}

		args[i]=NULL;

		if(strcmp(args[0],"cd")==0){
			if(args[1]==NULL){
				char *home = getenv("HOME");
				if(home==NULL)
				home="/";
				if(chdir(home)!=0)
				perror("cd failed");
			}
			else{
				if(chdir(args[1])!=0)
				perror("cd failed");
			}
			continue;
		}
		
		else if(strcmp(args[0],"pwd")==0){
			char cwd[1024];
			if(getcwd(cwd,sizeof(cwd))!=NULL){
				printf("%s\n",cwd);
			}
			else{
				perror("pwd failed");
			}
			continue;
		}
		
		else if(strcmp(args[0],"echo")==0){
			for(int j=1;args[j]!=NULL;j++){
				printf("%s ",args[j]);
				if(args[j+1]!=NULL)
				printf(" ");
			}
			printf("\n");
			continue;
		}

		pid_t pid=fork();

		if(pid==0){
			execvp(args[0],args);
			perror("Exec Failed");
			return 1;
		}
		else{
			wait(NULL);
		}
	}

	return 0;
}

