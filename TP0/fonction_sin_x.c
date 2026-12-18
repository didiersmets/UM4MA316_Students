#include <stdio.h>
#include <stdlib.h>
#include <math.h>


int main(int argc,char **argv){
    int n=atoi(argv[1]);
    FILE *fp=fopen("sin.dat","w");
    double x_min=-6*M_PI;
    double x_max=6*M_PI;
    double delta_x=(x_max-x_min)/(n-1);
    for(int j=0;j<n;j++){
        double x=x_min+j*delta_x;
        double y=sin(x)/x;
        fprintf(fp,"%f  %f\n",x,y);
    }
    fclose(fp);
    return 0;
}