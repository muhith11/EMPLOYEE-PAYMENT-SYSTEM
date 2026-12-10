#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>
#include<ctype.h>
#define DATA_FILE "payroll.dat"//The data where it is stored
#define MAX_Employee 100//preprocessor directive 
#define PF_Rate 5.0//Provident Fund Rate
struct Employee{
    unsigned int emp_id;
    char name[50];
    char department[30];
    double base_salary;
    float tax_rate;
};

struct Payslip{
    long long int base_cents;
    long long int tax_cents;
    long long int pf_cents;
    long long int total_deduct_cents;
    long long int net_cents;
};//Define payslip for employees

struct Employee employees[MAX_Employee];//Global variable
int count=0;//Total Amount of Employee

void clear(){
    while(getchar()!='\n');
}//To avoid enter or new line 

void print_money(long long cents) {
    printf("%lld.%02lld",cents/100,cents%100);
}
//To Calculate Money in cents to be more Accurate
struct Payslip calculate_payslip(struct Employee emp) {
    struct Payslip p;
    p.base_cents=llround(emp.base_salary*100.0);
    p.tax_cents=llround(p.base_cents*((double)emp.tax_rate/100.0));
    p.pf_cents=llround(p.base_cents*(PF_Rate/100.0));
    p.total_deduct_cents=p.tax_cents + p.pf_cents;
    if (p.total_deduct_cents > p.base_cents) {
        p.total_deduct_cents = p.base_cents;
    }
    p.net_cents = p.base_cents - p.total_deduct_cents;
    return p;
}
//Check  Employee ID AND RECORDS
int find_employee(unsigned int id){
    for(int i=0;i<count;i++){
     if(employees[i].emp_id==id){
        return i;
     }
    } 
    return -1; 
}
//Format the money attached to a string
void format_money(long long cents,char *str){
    sprintf(str,"%lld.%02lld",cents/100,cents%100);
}
//ADD EMPLOYEE
void add_employee(){
    if(count>=MAX_Employee){
        printf("ERROR!\nDatabase is full!\nMAximum %d employees are alllowed\n",MAX_Employee);
        return;
    }
    
    struct Employee emp;
    long long id;
    printf("\n---Add New Employee---\n");
   
    while(1){
        printf("ENTER EMPLOYEE ID : ");
        if(scanf("%lld",&id) !=1 || id<=0){
            printf("ERROR!INVALID ID!\nPLEASE ENTER CORRECT ID NUMBER\n");
            clear();
            continue;
        }
        
        clear();
        
        if(find_employee((unsigned int)id)!=-1){//If the Id is new it must return -1 
            printf("ERROR!This ID already exist!\nTry another one!\n");
            continue;
        }
        
        emp.emp_id=(unsigned int)id;
        break;
    }   
    
    printf("Enter Name: ");
    fgets(emp.name,sizeof(emp.name),stdin);
    emp.name[strcspn(emp.name, "\n")] = '\0';//to remove enter(\n) from the string input
    
    printf("Enter Department: ");
    fgets(emp.department, sizeof(emp.department), stdin);
    emp.department[strcspn(emp.department, "\n")] = '\0';
    
    while(1){
        printf("Enter Base Salary: ");
        if(scanf("%lf",&emp.base_salary)!=1 || emp.base_salary<0){
           printf("ERROR!\nSalary cannot be negative!\nTry again\n");
           clear();
           continue;
        }
        clear();
        break;
    }
  
    while (1) {
        printf("Enter Tax Rate (0 - 100%%): ");
        if (scanf("%f", &emp.tax_rate) != 1 || emp.tax_rate < 0 || emp.tax_rate > 100) {
            printf(" ERROR!\nTax rate must be between 0 and 100!\n");
            clear();
            continue;
        }
        clear();
        break;
    }
    
    employees[count]=emp;
    count++;
    printf("\nSuccessfully added Employee %s (ID: %u)!\n", emp.name, emp.emp_id);
}

void compute_net_pay(){
    
    unsigned int id;
    printf("\nEnter Employee ID to generate payslip: ");
    
    if(scanf("%u",&id)!=1){
        printf("Invalid ID!\nTRY AGIAN!\n");
        clear();
        return;
    }
    clear();
    
    int idx=find_employee(id);
    if(idx==-1){
        printf("ERROR!\nEmployee ID %u not found!\n",id);
        return;
    }
    
    struct Employee emp=employees[idx];
    struct Payslip p=calculate_payslip(emp);
    //To align the column we choose string as money input
    
    char base_s[30], tax_s[30], pf_s[30], ded_s[30], net_s[30];
    format_money(p.base_cents,base_s);
    format_money(p.tax_cents,tax_s);
    format_money(p.pf_cents,pf_s);
    format_money(p.total_deduct_cents,ded_s);
    format_money(p.net_cents,net_s);
    printf("\n=========================================\n");
    printf("            EMPLOYEE PAYSLIP             \n");
    printf("=========================================\n");
    printf(" %-15s : %u\n","Employee ID",emp.emp_id);
    printf(" %-15s : %s\n","Name",emp.name);
    printf(" %-15s : %s\n","Department",emp.department);
    printf("-----------------------------------------\n");
    printf(" %-22s : %14s\n","Description","Amount");
    printf("-----------------------------------------\n");
    printf(" %-22s : %14s\n","Base Salary",base_s);
    printf(" Income Tax (%5.2f%%)  :  %14s\n",emp.tax_rate,tax_s);
    printf(" Provident Fund (%4.1f%%) : %14s\n",PF_Rate,pf_s);
    printf("-----------------------------------------\n");
    printf(" %-22s : %14s\n","Total Deductions",ded_s);
    printf(" %-22s : %14s\n","NET PAY",net_s);
    printf("=========================================\n");
}
//Salary Update for Employee
void update_salary() {
    unsigned int id;
    printf("\nEnter Employee ID to update salary: ");
    if (scanf("%u",&id)!= 1) {
        printf("Error!\nInvalid ID!\n");
        clear();
        return;
    }
    clear();
    int idx=find_employee(id);
    if (idx==-1) {
        printf("Error!\nEmployee ID %u not found!\n", id);
        return;
    }
    printf("Current Employee : %s\n", employees[idx].name);
    printf("Department       : %s\n",employees[idx].department);
    printf("Current Salary   : %.2lf\n", employees[idx].base_salary);
    double new_salary;
    while(1){
        printf("Enter New Base Salary: ");
        if(scanf("%lf",&new_salary)!= 1 || new_salary<0) {
            printf("ERROR!\nSalary cannot be negative!Try again!\n");
            clear();
            continue;
        }
        clear();
        break;
    }
    employees[idx].base_salary=new_salary;
    printf("\nSuccessfully Updated Salary for %s!\n",employees[idx].name);
}    

//Case Intensive Comparison
int same_string(char a[],char b[]){
    int i=0;
    while(a[i]!='\0' && b[i]!='\0'){
        if(tolower(a[i])!=tolower(b[i])){
            return 0;
        }
        i++;
    }
    return(a[i]=='\0' && b[i]=='\0');
}

//Dept report
void dept_report(){
    if(count==0){
        printf("NO Employees in the system yet!\n");
        return;
    }
    
    char dept[30];
    printf("Enter Department Name for Report: ");
    fgets(dept,sizeof(dept),stdin);
    dept[strcspn(dept,"\n")]='\0';
    
    int found=0;
    long long sum_base=0,sum_tax=0,sum_net=0;//for total amount

    printf("\n==========================================================================\n");
    printf("                     DEPARTMENT REPORT: %s\n",dept);
    printf("==========================================================================\n");
    printf(" %-6s | %-20s | %12s | %10s | %12s\n", "ID", "Name", "Base Salary", "Tax", "Net Pay");
    printf("--------------------------------------------------------------------------\n");
   
    for (int i=0;i<count;i++) {
      if(same_string(employees[i].department,dept)) {
        struct Payslip p=calculate_payslip(employees[i]);
        char base_s[30],tax_s[30],net_s[30];
        format_money(p.base_cents,base_s);
        format_money(p.tax_cents,tax_s);
        format_money(p.net_cents,net_s);
        printf(" %-6u | %-20.20s | %12s | %10s | %12s\n",employees[i].emp_id,employees[i].name,base_s,tax_s,net_s);
        sum_base+=p.base_cents;
        sum_tax+=p.tax_cents;
        sum_net+=p.net_cents;
        found++;
        }   
    }
    if(found==0) {
        printf("No employees found in '%s' department\n",dept);
        return;
    }
    //summary footer
    char t_base[30], t_tax[30], t_net[30];
    format_money(sum_base, t_base);
    format_money(sum_tax, t_tax);
    format_money(sum_net, t_net);
    printf("--------------------------------------------------------------------------\n");
    printf(" %-6s | %-20s | %12s | %10s | %12s\n","TOTAL","",t_base,t_tax,t_net);
    printf("==========================================================================\n");
    printf("Total Employees in %s: %d\n",dept,found);
}
//Save to File
void save_to_file(){
    FILE *fp=fopen(DATA_FILE,"w");//opening a file , access for write only  //File *fp is a file pointer which allocates file memory address
    if(fp==NULL) {
      printf("\nCould not open file '%s' for saving...\n",DATA_FILE);//If somwhoe the harddis is full or fail to open data dile to overwrite
      return;
    }

    for(int i=0;i<count;i++) {
    fprintf(fp,"%u|%s|%s|%.2lf|%.2f\n",employees[i].emp_id,employees[i].name,employees[i].department,employees[i].base_salary,employees[i].tax_rate);
    //File Print like normal printf but in data file
    }
    fclose(fp);//closing the data file,permanently saved otherwise data will be unstable means buffering
    printf("Successfully Saved Employee's Record...\nEmployee Count: %d\n",count);
}
void load_from_file() {
    FILE *fp=fopen(DATA_FILE,"r");//access to read only mode 
    if (fp==NULL) {
       printf("No previous data file found!\nStarting fresh...\n");
       return;
    }

    count = 0;
    struct Employee emp;
    
    while(count<MAX_Employee && fscanf(fp,"%u|%49[^|]|%29[^|]|%lf|%f\n",&emp.emp_id,emp.name,emp.department,&emp.base_salary,&emp.tax_rate)==5){
      employees[count]=emp;
      count++;
    }
    fclose(fp);
    printf("Loaded %d employee's records from '%s'\n",count, DATA_FILE);
    
}    
int main(){
    int choice;
    printf("=========================================\n");
    printf("   EMPLOYEE PAYROLL MANAGEMENT SYSTEM    \n");
    printf("=========================================\n");
    load_from_file();
    while(1){
        printf("\n-----MAIN MENU-----\n");
        printf(" 1.Add New Employee\n");
        printf(" 2.Update Employee Salary\n");
        printf(" 3.Compute Net Pay(Payslip)\n");
        printf(" 4.Department-wise Payroll Report\n");
        printf(" 5.Saved Records\n");
        printf(" 6.Save & Exit\n");
        printf("------------------------\n");
        printf("Enter your choice(1-6): ");
    if(scanf("%d",&choice)!=1) {
        printf("Invalid input!!\nPlease enter a number between 1-6\n");
        clear();
        continue;
    }
    clear();
    switch(choice) {
        case 1:
            add_employee();
            break;            
        case 2:
            update_salary();
            break;
        case 3:
            compute_net_pay();
            break;
        case 4:
            dept_report();
            break;
        case 5:
            save_to_file();
            break;
        case 6:
            save_to_file();
            printf("\nExiting Payroll Management System...\nGoodbye!\n");
            return 0;
        default:
            printf("Invalid choice!!\nPlease select between 1 and 6\n");
            break;
    }
    }
    return 0;
}