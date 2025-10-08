#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<signal.h>
#include<sys/wait.h>
pid_t child_pid;
void sighup_handler(int signum){
printf("Child received SIGHUP signal from parent.\n");
}
void sigint_handler(int signum){
printf("Child received SIGINT signal from parent.\n");
}
void sigquit_handler(int signum){
printf("Child received SIGQUIT signal from parent and is terminating: My Papa has
Killed me!!!\n");
exit(0);
}
int main(){
if((child_pid=fork())==-1){
perror("fork");
return 1;
}
if(child_pid==0){
signal(SIGHUP,sighup_handler);
signal(SIGINT,sigint_handler);
signal(SIGQUIT,sigquit_handler);
while(1){
}
}else{
int seconds=0;
int max_seconds=15;
while(seconds<max_seconds){
sleep(3);
kill(child_pid,SIGHUP);
seconds+=3;
}
kill(child_pid,SIGQUIT);
wait(NULL);
}
return 0;
}