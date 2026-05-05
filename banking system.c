#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>




void str_lower(char* str)
{
    int i;
    for (i = 0; str[i]; i++)
    {
        str[i] = tolower(str[i]);
    }
}


int is_blank(char *str) {
    int i;
    for (i = 0; str[i]; i++) {
        if (!isspace(str[i])) return 0;
    }
    return 1;
}


int is_digits(char *str){
    int i;
    for (i = 0; str[i]; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}


typedef struct
{
    int day;
    int month;
    int year;
} date;
typedef struct
{
    char account_no[11];
    char name[100];
    char email[100];
    float balance;
    char mobile[100];
    date date_opened;
    int status;
} account;
typedef struct
{
    char username[100];
    char password[100];
} user;
char* months(int x)
{
    switch (x)
    {
    case 1:
        return "January";
    case 2:
        return "February";
    case 3:
        return "March";
    case 4:
        return "April";
    case 5:
        return "May";
    case 6:
        return "June";
    case 7:
        return "July";
    case 8:
        return "August";
    case 9:
        return "September";
    case 10:
        return "October";
    case 11:
        return "November";
    case 12:
        return "December";


    default:
        break;
    }
}




void load(account accounts[], int* count)
{
    FILE *prf;
    prf = fopen("accounts.txt", "r");


    if (prf == NULL)
    {
        return;
    }
    int n = 0;


    while (!feof(prf))
    {
        char line[200];
        fgets(line,200,prf);
        if (is_blank(line)) continue;
        char* token = strtok(line, ",");
        strcpy(accounts[n].account_no, token);
        token = strtok(NULL, ",");
        strcpy(accounts[n].name, token);
        token = strtok(NULL, ",");
        strcpy(accounts[n].email, token);
        token = strtok(NULL, ",");
        accounts[n].balance = atof(token);
        token = strtok(NULL, ",");
        strcpy(accounts[n].mobile, token);
        token = strtok(NULL, ",");
        char date_str[15];
        strcpy(date_str,token);
        token = strtok(NULL, ",");
        if (strstr(token, " active")) accounts[n].status = 1;
        else accounts[n].status = 0;
        char *datetok = strtok(date_str, "-");
        accounts[n].date_opened.month = atoi(datetok);
        datetok = strtok(NULL, "-");
        accounts[n].date_opened.year = atoi(datetok);
        n++;
    }


    *count = n;


}




void save(account accounts[], int* count)
{
    FILE *prf = fopen("accounts.txt", "w");
    if (prf == NULL)
    {
        printf("Error saving changes\n");
        return;
    }
    int i;
    for (i = 0; i < *count; i++)
    {
        fprintf(prf,"%s,%s,%s,%.2f,%s,%d-%d, ", accounts[i].account_no, accounts[i].name, accounts[i].email, accounts[i].balance, accounts[i].mobile, accounts[i].date_opened.month, accounts[i].date_opened.year);
        if (accounts[i].status) fprintf(prf, "active");
        else fprintf(prf, "inactive");
        if (i != *count - 1) fprintf(prf,"\n");
    }
    printf("Saved changes successfully\n");
    fclose(prf);




}


void transactions(char account_no[], char type[], float amount, char other_no[]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int day = t->tm_mday;
    int month = t->tm_mon + 1;
    int year = t->tm_year + 1900;
    char filename[15];
    strcpy(filename, account_no);
    strcat(filename, ".txt");
    FILE* prf;
    prf = fopen(filename, "a");
    if (prf == NULL) {
        printf("Error opening file\n");
        return;
    }
    if (!strcmp(type,"deposit")) {
        fprintf(prf, "DEPOSIT,%.2f,%d-%d-%d\n",amount,day,month,year);
    } else if (!strcmp(type, "withdraw")) {
        fprintf(prf, "WITHDRAW,%.2f,%d-%d-%d\n",amount,day,month,year);
    }
    else if (!strcmp(type, "transfer_to")) {
        fprintf(prf, "TRANSFER_TO_%s,%.2f,%d-%d-%d\n",other_no,amount,day,month,year);
    }
    else if (!strcmp(type, "transfer_from")) {
        fprintf(prf, "TRANSFER_FROM_%s,%.2f,%d-%d-%d\n",other_no,amount,day,month,year);
    }
    fclose(prf);
}


int dailylimit(char account_no[], float amount) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int day = t->tm_mday;
    int month = t->tm_mon + 1;
    int year = t->tm_year + 1900;
    FILE* prf;
    char filename[15];
    strcpy(filename, account_no);
    strcat(filename, ".txt");
    prf = fopen(filename, "r");
    if (prf == NULL) {
        return 0;
    }
    float total_today = 0.0;
    char line[100];
    while (fgets(line, 100, prf)) {
        int d; int m; int y;
        float a;
        if (sscanf(line, "WITHDRAW,%f,%d-%d-%d", &a, &d, &m, &y) == 4) {
            if (d == day && y == year && m == month) {
                total_today = total_today + a;
            }
        }
    }
    if ((total_today + amount) > 50000) {
        return 1;
    } else return 0;
}
typedef struct {
    char type[50];
    float amount;
    date d;
} trans;
void report(int logged_in, account accounts[], int size) {
    if (!logged_in) {
        printf("Please login\n");
    } else {
        int i,found = 0;
        char acc_no[11];
        printf("Enter account number: ");
        scanf("%10s", acc_no);
        for (i = 0; i < size; i++) {
            if (!strcmp(acc_no, accounts[i].account_no)) {found = 1; break;}
        }
        if (found) {
            char filename[15];
            strcpy(filename, acc_no);
            strcat(filename, ".txt");
            FILE* prf;
            prf = fopen(filename, "r");
            printf("\n");
            if (prf == NULL) {
                printf("Account has 0 transactions\n");
                return;
            }
            trans arr[100];
            int n=0;
            char line[200];
            while (fgets(line, 200, prf) != NULL) {
                if (is_blank(line)) continue;
                char* token = strtok(line,",");
                strcpy(arr[n].type, token);
                token = strtok(NULL,",");
                arr[n].amount = atof(token);
                token = strtok(NULL,"-");
                arr[n].d.day = atoi(token);
                token = strtok(NULL,"-");
                arr[n].d.month = atoi(token);
                token = strtok(NULL,"-");
                arr[n].d.year = atoi(token);
                n++;
            }
            int printed = 0;
            printf("Last 5 Transactions:\n");
            for (i = n - 1; i >= 0; i--) {

                if (printed == 5) break;
                if (!strcmp(arr[i].type, "DEPOSIT") || !strcmp(arr[i].type, "WITHDRAW")) {
                    printf("\n");
                    printf("Transaction Type: %s\n", arr[i].type);
                    printf("Amount: %.2f$\n", arr[i].amount);
                    printf("Date: %d-%d-%d\n", arr[i].d.day,arr[i].d.month,arr[i].d.year);
                    printed++;
                } else if (!strcmp(arr[i].type, "ACTIVE") || !strcmp(arr[i].type, "INACTIVE")) {
                    continue;
                }
                 else {
                    printf("\n");
                    char* tok = strtok(arr[i].type, "_");
                    tok = strtok(NULL,"_");
                    int send=0;
                    if (!strcmp(tok, "TO")) send = 1;
                    tok = strtok(NULL,"_");
                    if (send)
                        printf("Transaction Type: TRANSFER TO %s\n", tok);
                    else printf("Transaction Type: TRANSFER FROM %s\n", tok);
                    printf("Amount: %.2f$\n", arr[i].amount);
                    printf("Date: %d-%d-%d\n", arr[i].d.day,arr[i].d.month,arr[i].d.year);
                    printed++;
                }
            }
            printf("\n");


        } else {
            printf("Account doesn't exist\n");
        }
    }
}
void change_status (int *logged_in, account accounts[], int *count)
{
    if (*logged_in)
    {
        int i, found =0, j;
        char n[11];
        printf("Please input your account number\n");
        scanf("%s", &n);
        for(i=0; i< *count; i++)
        {
            if ( !strcmp(n, accounts[i].account_no))




            {
                found =1;
                j = i;
            }
        }
        if (!found)
            printf("Error, this account does not exist \n");
        else
        {
            int x= accounts[j].status;
            int h;
            printf("Your current status is: %s \n", x ? "ACTIVE" : "INACTIVE");
            printf("Press 1 if you want to change your status to ACTIVE. \nPress 0 to change status to INACTIVE.  \n");
            scanf(" %d", &h);
            while ( h!=1 && h!= 0)
            {
                printf("ERROR- enter either 1 for ACTIVE or 0 for INACTIVE \n");
                scanf("%d", &h);
            }
            if(x == h)
                printf("WARNING- your status is already %s ", h ? "ACTIVE" : "INACTIVE");
            else
            {


                accounts[j].status = h;
                printf("New updated status is %s \n", accounts[j].status ? "ACTIVE" : "INACTIVE");
            }  char confirm;
                printf("Save changes to file? (y/n): ");
                scanf(" %c", &confirm);
                confirm = tolower(confirm);
                while (confirm != 'n' && confirm != 'y')
                {
                    printf("Please enter y or n: ");
                    scanf(" %c", &confirm);
                    confirm = tolower(confirm);
                }
                if (confirm == 'y') {
                    save(accounts, count);
                }




        }
    }
    else
        printf("Please log in first \n");
}
void deposit(account s[],int loggedin,int size)
{
    int i,n=-1;
    float dep;
    char accnum[11];
    if(!loggedin)
        {printf("Please login\n");
return;}
   else
    {
        printf("Please enter account number\n");
        scanf("%10s", accnum);
        for(i=0; i<size; i++)
            if(strcmp(s[i].account_no,accnum)==0)
            {
                n=i;
                break;
            }
        if(n==-1)
        {

        while(n==-1)
        {
            printf("Account not found!\nPlease enter correct account number\n");
            scanf("%10s", accnum);
            for(i=0; i<size; i++)
                if(!strcmp(s[i].account_no,accnum))
                {
                    n=i;
                    break;
                }
        }}


        printf("Please enter amount to be deposited\n");
        scanf("%f", &dep);
        if(dep<=0)
        while(dep<=0)
        {printf("Please enter correct number\n");
         scanf("%f", &dep);
            }
        if(!s[n].status)
     {printf("Transaction cant be done account is inactive\n");
  return;  }




        else if(dep>10000)
         {printf("Transaction cant be done maximum deposit value is 10,000\n");
return;}


        else
        {
            s[n].balance+=dep;
            printf("Transaction is done successfully\n");
            char confirm;
            printf("Save changes to file? (y/n): ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
            while (confirm != 'n' && confirm != 'y')
            {
                printf("Please enter y or n: ");
                scanf(" %c", &confirm);
                confirm = tolower(confirm);
            }
            if (confirm == 'y') {
                save(s, &size);
                transactions(accnum,"deposit",dep,"X");
            }
        }
    }
}


void del(int* logged_in, account accounts[], int* count)
{
    if (*logged_in)
    {
        int i, found =0, j;
        char n[11];
        printf("Please input your account number\n");
        scanf("%s", &n);
        for(i=0; i< *count; i++)
        {
            if ( !strcmp(n, accounts[i].account_no))


                {found =1;
                    j = i;}
        }
        if (!found)
            printf("Error, your account number does not exist \n");
        else
        {
            if (accounts[j].balance != 0)
                printf("Error, cannot delete your account\n");
            else
            {
                for(i=j; i< (*count -1); i++)
                    accounts[i]=accounts[i+1];
                *count = (*count) -1;
                printf("Account deleted successfully! \n");
                char confirm;
                printf("Save changes to file? (y/n): ");
                scanf(" %c", &confirm);
                confirm = tolower(confirm);
                while (confirm != 'n' && confirm != 'y')
                {
                    printf("Please enter y or n: ");
                    scanf(" %c", &confirm);
                    confirm = tolower(confirm);
                }
                if (confirm == 'y') save(accounts, count);
            }




        }




    }
    else
        printf("Please log in first \n");
}
void deleteOne(account accounts[], int* count, int j) {
    int i;
    for(i=j; i< (*count -1); i++)
        accounts[i]=accounts[i+1];
    *count = (*count) -1;
}
void deleteMultiple(int logged_in, account accounts[], int *count) {
    if (!logged_in) {
        printf("Please login\n");
    } else {
        int option, i;
        int deleted = 0;
        printf("Choose one option:\n(1) Delete by date\n(2) Delete inactive accounts\n");
        scanf("%d", &option);
        while (option != 1 && option != 2) {
            printf("Please enter 1 or 2: ");
            scanf("%d", &option);
        }
        if (option == 1) {
            // Habeeba
        } else {
            time_t now = time(NULL);
            struct tm *t = localtime(&now);
            int month = t->tm_mon + 1;
            int year = t->tm_year + 1900;
            int currentMonths = (month) + (year*12);


            for (i = 0; i < *count; i++) {
                if (!accounts[i].status && accounts[i].balance == 0) {
                    int accountMonths = (accounts[i].date_opened.month) + (accounts[i].date_opened.year * 12);
                    if ((currentMonths - accountMonths) >= 3) {
                        deleteOne(accounts, count, i);
                        deleted++;
                    }
                }
            }

        }
        if (!deleted && option == 1) {
            printf("There are no accounts created on given date\n");
        }
        if (!deleted && option == 2) {
            printf("There are no inactive accounts for more than 90 days with empty balance\n");
        }
        if (deleted) {
            printf("Successfully deleted %d accounts\n", deleted);
            char confirm;
            printf("Save changes to file? (y/n): ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
            while (confirm != 'n' && confirm != 'y')
            {
                printf("Please enter y or n: ");
                scanf(" %c", &confirm);
                confirm = tolower(confirm);
            }
            if (confirm == 'y') save(accounts, count);
        }

    }
}
void modify(int* logged_in, account accounts[], int* count)
{
    if(*logged_in)
    {
        int i, found =0, mod;
        char x[11];
        printf("Please input your account number \n");
        scanf("%10s", x);
        for(i=0; i< *count; i++)
        {
            if ( !strcmp(x, accounts[i].account_no))
            {
                found =1;
                mod=i;
                break;
            }
        }
        if(found)
        {
            printf("Please input your modifications \n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);


            char n[100], m[100], e[100];
            printf("Name: \t \n");
            fgets(n,sizeof(n),stdin);
            while (is_blank(n))
            {
                printf("Enter valid name: \t\n");
                fgets(n,sizeof(n),stdin);
            }
            size_t len = strlen(n);
            if (len > 0 && n[len - 1] == '\n')
            {
                n[len - 1] = '\0';
            }
            strcpy(accounts[mod].name, n);
            printf("Mobile number: \t \n");
            fgets(m, sizeof(m), stdin);
            len = strlen(m);
            if (len > 0 && m[len - 1] == '\n')
            {
                m[len - 1] = '\0';
            }


            while(11 !=strlen(m))
            {
                printf("Please enter valid phone number: \t \n");
                fgets(m, sizeof(m), stdin);
                size_t len = strlen(m);
                if (len > 0 && m[len - 1] == '\n')
                {
                    m[len - 1] = '\0';
                }


            }




            strcpy(accounts[mod].mobile,m);
            printf("Email address: \t \n");
            fgets(e, sizeof(e), stdin);
            len = strlen(e);
            if (len > 0 && e[len - 1] == '\n')
            {
                e[len - 1] = '\0';
            }


            while ( strstr(e, "@") == NULL ||
                    strstr(e, ".") == NULL ||
                    e[0] == '@' ||
                    e[0] == '.' ||
                    e[strlen(e) - 1] == '@' ||
                    e[strlen(e) - 1] == '.' ||
                    strstr(e, "@")[1] == '.' )
            {
                printf("Please enter valid email: \t \n");
                fgets(e, sizeof(e), stdin);
                size_t len = strlen(e);
                if (len > 0 && e[len - 1] == '\n')
                {
                    e[len - 1] = '\0';
                }


            }
            strcpy(accounts[mod].email, e);
            char confirm;
            printf("Save changes to file? (y/n): ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
            while (confirm != 'n' && confirm != 'y')
            {
                printf("Please enter y or n: ");
                scanf(" %c", &confirm);
                confirm = tolower(confirm);
            }
            if (confirm == 'y') save(accounts, count);
        }
        else
            printf("Error, this account does not exist \n");
    }
    else
        printf("Please log in first \n");
}


void search(int* logged_in, account accounts[], int* count)
{
    if (*logged_in)
    {
        int i;
        char no[100];
        printf("Enter account number: ");
        scanf("%s", &no);
        int found = 0;
        for (i=0; i< *count; i++)
        {
            if (!strcmp(no, accounts[i].account_no))
            {
                found = 1;
                printf("Account Number: %s\n", accounts[i].account_no);
                printf("Name: %s\n", accounts[i].name);
                printf("Email: %s\n", accounts[i].email);
                printf("Balance: %.2f$\n", accounts[i].balance);
                printf("Mobile: %s\n", accounts[i].mobile);
                printf("Date Opened: %s %d\n", months(accounts[i].date_opened.month), accounts[i].date_opened.year);
                if (accounts[i].status) printf("Status: active\n");
                else printf("Status: inactive\n");


            }
        }
        if (!found) printf("Account doesn't exist\n");


    }
    else
    {
        printf("You are not logged in\n");
    }
}




void add(int *loggedin,account s[],int *size)
{
    int i;
    if(!*loggedin)
        printf("Please login\n");
    else
    {
        printf("Please enter name: ");
        gets(s[*size].name);
        while (is_blank(s[*size].name)) {
            printf("Please enter name: ");
            gets(s[*size].name);
        }
        s[*size].balance=0;
        int valid = 0;
        while (!valid)
        {
            printf("Please enter account number: ");
            gets(s[*size].account_no);
            if (strlen(s[*size].account_no) != 10)
            {
                printf("Must be 10 digits\n");
                continue;
            }
            if (!is_digits(s[*size].account_no))
            {
                printf("Invalid number\n");
                continue;
            }
            int duplicate = 0;
            for (i = 0; i < *size; i++)
            {
                if (!strcmp(s[*size].account_no, s[i].account_no))
                {
                    printf("Account number already exists\n");
                    duplicate = 1;
                    break;
                }
            }
            if (!duplicate) valid = 1;
        }
        printf("Please enter phone number: ");
        gets(s[*size].mobile);
        while(11 !=strlen(s[*size].mobile))
        {
            printf("Please enter valid phone number: ");
            gets(s[*size].mobile);
        }
        s[*size].status=1;
        printf("Please enter email: ");
        gets(s[*size].email);
        while(strstr(s[*size].email,"@") == NULL || strstr(s[*size].email,".") == NULL || s[*size].email[0] == '@' || s[*size].email[0] == '.' || s[*size].email[strlen(s[*size].email) - 1] == '@' || s[*size].email[strlen(s[*size].email) - 1] == '.' || strstr(s[*size].email,"@")[1] == '.')
        {
            printf("Please enter valid email: ");
            gets(s[*size].email);
        }
        time_t now = time(NULL);
        struct tm *t = localtime(&now);




        s[*size].date_opened.month = t->tm_mon + 1;
        s[*size].date_opened.year  = t->tm_year + 1900;
        *size = *size + 1;






        printf("Account added successfully\n");
        char confirm;
        printf("Save changes to file? (y/n): ");
        scanf(" %c", &confirm);
        confirm = tolower(confirm);
        while (confirm != 'n' && confirm != 'y')
        {
            printf("Please enter y or n: ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
        }
        if (confirm == 'y') save(s, size);
    }




}




void advancedsearch(int* logged_in, account accounts[], int* count)
{
    if (*logged_in)
    {
        char keyword[100];
        printf("Please enter a keyword: ");
        gets(keyword);
        int found = 0;




        for (int i = 0; i < *count; i++)
        {
            char name_lower[100];
            strcpy(name_lower, accounts[i].name);
            str_lower(name_lower);
            str_lower(keyword);
            if (strstr(name_lower, keyword) != NULL)
            {
                found = 1;
                printf("\n");
                printf("Account Number: %s\n", accounts[i].account_no);
                printf("Name: %s\n", accounts[i].name);
                printf("Email: %s\n", accounts[i].email);
                printf("Balance: %.2f$\n", accounts[i].balance);
                printf("Mobile: %s\n", accounts[i].mobile);
                printf("Date Opened: %s %d\n", months(accounts[i].date_opened.month), accounts[i].date_opened.year);
                if (accounts[i].status) printf("Status: active\n");
                else printf("Status: inactive\n");
                printf("\n");




            }








        }
        if (!found) printf("No results\n");








    }
    else printf("Please login\n");
}


void withdraw(account s[],int loggedin,int size)
{int i,n=-1;
float value;
char accnum[11];
    if(!loggedin)
printf("Please login\n");
else
{printf("Please enter account number\n");
gets(accnum);
for(i=0;i<size;i++)
    if(!strcmp(s[i].account_no, accnum))
        n=i;
    if(n==-1)
while(n==-1)
{printf("Account not found please enter correct account number\n");
gets(accnum);
for(i=0;i<size;i++)
    if(!strcmp(s[i].account_no, accnum))
    n=i;}
if(s[n].status==0)
{printf("WARNING transaction cant be completed inactive account\n");
    return;}
    printf("Welcome %s!!\nPlease enter ammount you want to withdraw\n", s[n].name);
    scanf("%f", &value);
    if (value < 0) {
        printf("Please enter valid amount\n");
        return;
    }
    if(value>10000)
    while(value>10000)
   {printf("Value exceeds limit of 10k per transaction\n");
    scanf("%f", &value);}
    if(dailylimit(s[n].account_no,value))
    {printf("Transaction failed value exceeded daily limit\n");
        return;
    }
    if (s[n].balance < value) {
        printf("Not enough money to withdraw\n");
        return;
    }
       else
       {s[n].balance-=value;
       printf("Transaction done successfully\nThank you for banking us!!\n");
           char confirm;
        printf("Save changes to file? (y/n): ");
        scanf(" %c", &confirm);
        confirm = tolower(confirm);
        while (confirm != 'n' && confirm != 'y')
        {
            printf("Please enter y or n: ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
        }
        if (confirm == 'y') {
            save(s, &size);
            transactions(accnum, "withdraw", value, "X");
        }
       }


}
}


void sortByName(account accounts[], int *count)
{
    int i,j;
    for (i=0; i< *count; i++)
    {
        for(j=(i+1); j< *count; j++)
        {
            account temp = accounts[i];
            if(strcmp(accounts[i].name,accounts[j].name) > 0 )
            {
                accounts[i] =accounts[j];
                accounts[j] = temp;
            }
        }
    }


}
void sortByDate(account accounts[], int *count)
{
    int i,j;
    for (i=0; i< *count; i++)
    {
        for(j=(i+1); j< *count; j++)
        {
            account temp = accounts[i];
            if( (accounts[i].date_opened.year) > (accounts[j].date_opened.year) )
            {
                accounts[i] = accounts[j];
                accounts [j]= temp;
            }
            else if ((accounts[i].date_opened.year) == (accounts[j].date_opened.year) )
            {
                if ((accounts[i].date_opened.month) > (accounts[j].date_opened.month))
                {
                    accounts[i] = accounts[j];
                    accounts [j]= temp;
                }
            }


        } } }
        void sortByBalance(account accounts[], int *count)
        {
            int i,j;
            for (i=0; i< *count; i++)
            {
                for(j=(i+1); j< *count; j++)
                {
                    account temp = accounts[i];
                    if((accounts[i].balance) > (accounts[j].balance) )
                    {
                        accounts[i] = accounts[j];
                        accounts [j]= temp;


                    }
                }
            }
        }
        void sortByStatus(account accounts[], int *count)
        {
             int i,j;
            for (i=0; i< *count; i++)
            {
                for(j=(i+1); j< *count; j++)
                {
                    account temp = accounts[i];
                    if((accounts[i].status) > (accounts[j].status) )
                    {
                        accounts[i] = accounts[j];
                        accounts [j]= temp;


                    }
                }
            }
        }
void print(int *logged_in, account accounts[], int *count)
        {
            if (*logged_in)
            {
                int x,i;
                printf("How do you want to sort the data of accounts? \nSort by:\n");
                printf("1-Name \n2-Date Opened\n3-Balance\n4-Status\n");
                printf("Press a number from 1-4 according to your choice of sorting: ");
                scanf("%d", &x);
                 while ( x!=1 && x!= 2 && x!=3 && x!=4)
            {
                printf("ERROR- enter from 1 to 4 only \n");
                scanf("%d", &x);
            }
                switch (x)
                {
                case 1:
                    sortByName(accounts,count);
                    break;
                case 2:
                    sortByDate(accounts,count);
                    break;
                case 3:
                    sortByBalance(accounts,count);
                    break;
                case 4:
                    sortByStatus(accounts,count);
                    break;
                }
                for (i=0; i< *count; i++)
                {
                    printf("\n");
                    printf("Account Number: %s\n", accounts[i].account_no);
                    printf("Name: %s\n", accounts[i].name);
                    printf("Email: %s\n", accounts[i].email);
                    printf("Balance: %.2f$\n", accounts[i].balance);
                    printf("Mobile: %s\n", accounts[i].mobile);
                    printf("Date Opened: %s %d\n", months(accounts[i].date_opened.month), accounts[i].date_opened.year);
                    if (accounts[i].status) printf("Status: active\n");
                    else printf("Status: inactive\n");




                }
            }
            else
                printf("Please log in first \n");
}


void transfer(int *logged_in, account accounts[], int *count)
{
    if (!*logged_in)
    {
        printf("Please login first\n");
        return;
    }
    char sender[11], receiver[11];
    int senderIndex = -1, receiverIndex = -1;
    float amount;
    int i;
    printf("Enter sender account number: ");
    scanf("%10s", sender);
    printf("Enter receiver account number: ");
    scanf("%10s", receiver);
    for (i = 0; i < *count; i++)
    {
        if (!strcmp(accounts[i].account_no, sender))
            senderIndex = i;
        if (!strcmp(accounts[i].account_no, receiver))
            receiverIndex = i;
    }
    if (senderIndex == -1 || receiverIndex == -1)
    {
        printf("Sender or receiver account not found\n");
        return;
    }


    if (!accounts[senderIndex].status || !accounts[receiverIndex].status)
    {
        printf("Transfer cannot be completed due to inactive account\n");
        return;
    }
    printf("Enter transfer amount: ");
    scanf("%f", &amount);
    if (amount <= 0)
    {
        printf("Invalid amount\n");
        return;
    }
    if (accounts[senderIndex].balance < amount)
    {
        printf("Sender doesn't have enough balance\n");
        return;
    }
    accounts[senderIndex].balance -= amount;
    accounts[receiverIndex].balance += amount;
    printf("Transfer completed successfully\n");
    char confirm;
    printf("Save changes to file? (y/n): ");
    scanf(" %c", &confirm);
    confirm = tolower(confirm);
    while (confirm != 'n' && confirm != 'y')
        {
            printf("Please enter y or n: ");
            scanf(" %c", &confirm);
            confirm = tolower(confirm);
        }
    if (confirm == 'y') {
        save(accounts, count);
        transactions(sender,"transfer_to",amount,receiver);
        transactions(receiver,"transfer_from",amount,sender);
    }
}


void login(int* logged_in, account accounts[], int* count)
{
    if (*logged_in) printf("You are already logged in\n");
    else
    {
        char username[100];
        char password[100];
        printf("Enter username: ");
        gets(username);
        printf("Enter password: ");
        gets(password);
        FILE *prf;
        prf = fopen("users.txt", "r");
        if (prf == NULL)
        {
            printf("Error opening file\n");
            return;
        }
        user x;
        int found = 0;
        while (!feof(prf))
        {
            fscanf(prf,"%s %s", x.username, x.password);
            if (!strcmp(username, x.username) && !strcmp(password, x.password))
            {
                found = 1;
                *logged_in = 1;
                load(accounts, count);
                break;
            }
        }
        if (found) printf("Logged in\nType 'menu' to access all commands\n");
        else printf("Incorrect username or password\n");
    }




}
void menu(int logged_in)
{
    printf("List of commands:\n");
    if (!logged_in)
    {
        printf("- LOGIN\n- QUIT\n");
    }
    else
    {
        printf("- ADD\n- DELETE\n- MODIFY\n- SEARCH\n- ADVANCED SEARCH\n- CHANGE_STATUS\n- WITHDRAW\n- DEPOSIT\n- TRANSFER\n- REPORT\n- PRINT\n- DELETE MULTIPLE\n- QUIT\n");
    }
}


void run()
{
    int logged_in=0;
    char input[100];
    account accounts[100];
    int account_count = 0;
    printf("Welcome to the banking system!\n");
    printf("Type 'menu' to get list of commands\n");
    printf("> ");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = '\0';
    str_lower(input);
    while (strcmp(input,"quit"))
    {




        if (!strcmp(input,"menu")) menu(logged_in);


        if (!strcmp(input, "login")) login(&logged_in, accounts, &account_count);


        if (!strcmp(input, "search")) search(&logged_in, accounts, &account_count);


        if (!strcmp(input, "advanced search")) advancedsearch(&logged_in, accounts, &account_count);


        if (!strcmp(input, "add")) add(&logged_in, accounts, &account_count);


        if (!strcmp(input, "delete")) del(&logged_in, accounts, &account_count);


        if (!strcmp(input, "deposit")) deposit(accounts, logged_in, account_count);


        if (!strcmp(input, "modify")) modify(&logged_in, accounts, &account_count);


        if (!strcmp(input, "transfer")) transfer(&logged_in, accounts, &account_count);


        if (!strcmp(input, "report")) report(logged_in, accounts, account_count);


        if (!strcmp(input, "change status")) change_status(&logged_in, accounts, &account_count);


        if (!strcmp(input, "withdraw")) withdraw(accounts, logged_in, account_count);


        if (!strcmp(input, "print")) print(&logged_in, accounts, &account_count);


        if (!strcmp(input, "delete multiple")) deleteMultiple(logged_in, accounts, &account_count);




        printf("> ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';
        str_lower(input);
    }


}




int main()
{
    run();


    return 0;
}
