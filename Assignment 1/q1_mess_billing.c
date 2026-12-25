/* Q1 Tasks 1-4: records, billing, parallel arrays, memory layout */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define MAX_RECORDS 100000
typedef struct {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
} MealRecord;

static int read_records(const char *path, MealRecord a[], int cap, int *rejected) {
    FILE *fp=fopen(path,"r"); char line[256]; int n=0, ln=0;
    *rejected=0;
    if(!fp){ perror(path); return -1; }
    while(fgets(line,sizeof line,fp)) {
        MealRecord x; char extra;
        ++ln;
        if(sscanf(line,"%d %29s %c %d %f %c",&x.id,x.name,&x.meal,&x.qty,&x.rate,&extra)!=5 ||
           (x.meal!='B'&&x.meal!='L'&&x.meal!='D') || x.qty<0 || x.rate<0) {
            printf("Rejected line %d: %s",ln,line); ++*rejected; continue;
        }
        if(n==cap){ fprintf(stderr,"Capacity exceeded\n"); break; }
        a[n++]=x;
    }
    fclose(fp); return n;
}
static float total_for(const MealRecord a[],int n,int id) {
    float s=0; for(int i=0;i<n;i++) if(a[i].id==id) s+=a[i].qty*a[i].rate; return s;
}
static void report(const MealRecord a[],int n) {
    int done[MAX_RECORDS], nd=0, best=-1; float high=-1;
    puts("\nID    NAME                         MEAL QTY RATE     ");
    for(int i=0;i<n;i++) printf("%-5d %-28s %c    %-3d %.2f\n",a[i].id,a[i].name,a[i].meal,a[i].qty,a[i].rate);
    puts("\nSTUDENT TOTALS");
    for(int i=0;i<n;i++) {
        int seen=0; for(int j=0;j<nd;j++) if(done[j]==a[i].id) seen=1;
        if(!seen){ float t=total_for(a,n,a[i].id); done[nd++]=a[i].id;
            printf("%d %-20s %.2f\n",a[i].id,a[i].name,t);
            if(t>high){high=t;best=i;}
        }
    }
    if(best>=0) printf("Highest bill: %s (ID %d) = %.2f\n",a[best].name,a[best].id,high);
}
int main(int argc,char **argv) {
    MealRecord a[MAX_RECORDS]; int rejected=0;
    const char *path=argc>1?argv[1]:"mess.txt";
    int n=read_records(path,a,MAX_RECORDS,&rejected);
    if(n<0) return 1;
    printf("Accepted: %d  Rejected: %d\n",n,rejected); report(a,n);
    printf("\nsizeof: char=%zu int=%zu float=%zu double=%zu MealRecord=%zu\n",
      sizeof(char),sizeof(int),sizeof(float),sizeof(double),sizeof(MealRecord));
    printf("offsets: id=%zu name=%zu meal=%zu qty=%zu rate=%zu\n",
      offsetof(MealRecord,id),offsetof(MealRecord,name),offsetof(MealRecord,meal),
      offsetof(MealRecord,qty),offsetof(MealRecord,rate));
    return 0;
}