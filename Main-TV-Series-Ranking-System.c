#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct serie {
    char SerieName[20];
    int ID;
    int NumSeasons;
    char active;
    int rank;
    int* watchingDetails;
 }serie;

int get_valid_input(); //function to get a valid input from the user.
int showMenu(int* p_num);
int ValidFilesForUnify();
int unifyDatabase(FILE* fs , FILE* fw);
serie** getUnifyDatabaseDetails(FILE* fs , int num_series);
void printSeriesList(serie** seriesData, int num_series);
int get_valid_serieCode(serie** seriesData, int num_series);
int get_valid_seasonNumber(int num_seasons);
void addWatchingDetails(serie** seriesData, int num);
void printWatchingDetails();
void printSeriesByRank(serie** seriesData, int num_series);
void makeSeriesFileSortedByRank(serie** seriesData, int num_series);
void freeMemory(serie** seriesData, int num_series);

int main() {
    int option = 0;
    int unifyDone = 0;
    int detailsLoaded = 0;
    int num_series = 0;
    serie** seriesData = NULL;

    while (1) {
        showMenu(&option);
        switch (option) {
            case 1:
                if (unifyDone) {
                    printf("Unify database has been done already!\n");
                    break;
                }
                num_series = ValidFilesForUnify();
                unifyDone = 1;
                break;

            case 2:
                if (!unifyDone) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                FILE* fw = fopen("watching.txt", "w");
                fclose(fw);
                FILE* fs = fopen("series.txt", "r");
                seriesData = getUnifyDatabaseDetails(fs,num_series);
                fclose(fs);
                printf("Get Unify Database Details Succeeded\n");
                detailsLoaded = 1;
                break;

            case 3:
                if (!unifyDone || !detailsLoaded) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                printSeriesList(seriesData, num_series);
                break;

            case 4:
                if (!unifyDone || !detailsLoaded) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                addWatchingDetails(seriesData, num_series);
                break;

            case 5:
                if (!unifyDone || !detailsLoaded) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                printWatchingDetails();
                break;

            case 6:
                if (!unifyDone || !detailsLoaded) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                printSeriesByRank(seriesData, num_series);
                break;

            case 7:
                if (!unifyDone || !detailsLoaded) {
                    printf("Get unify database details before using this option!\n");
                    break;
                }
                makeSeriesFileSortedByRank(seriesData, num_series);
                break;

            case 8:
                freeMemory(seriesData, num_series);
                return 0;

            default:
                printf("default:\n");
        }
    }
}


int get_valid_input() {
    // returns the valid input.
    char buffer[10000];
    int number;

    while (1) {
        //flushStdin();
        // gets a full row of input from the user - checks if the input is legal.
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            // Either there is an input error or we reached EOF before we received anything.
            printf("Wrong input, try again: ");
            continue;  //back for another input
        }

        if (buffer[0] == ' ' || buffer[0] == '\t' || buffer[0] == '\n') {
            printf("Wrong input, try again: ");
            continue;
        }

        // trying to convert the input to an integer
        char extra;
        if (sscanf(buffer, "%d %c", &number, &extra) != 1) {
            // if there is another char after the integer, not including spaces, it is an illegal input.
            printf("Wrong input, try again: ");
            continue; //back for another input
        }

        // the input is integer. is it in the range?
        if (number >= 1 && number <= 8)
            return number; // valid input
        if (number >= 0 && number <= 99) {
            printf("Wrong input, try again: ");
            continue; // back for another input
        }
        printf("Wrong input, try again: ");
    }
}

int showMenu(int* p_num) {
//    int valid = 0;
    printf("********** Main Menu **************\n");
    printf("1. Unify Database\n");
    printf("2. Get Unify Database Details\n");
    printf("3. Print The Series List Sorted By Code\n");
    printf("4. Add Watching Details\n");
    printf("5. Show All Watching Details\n");
    printf("6. Print Series Sorted By Rank\n");
    printf("7. Make Series File Sorted By Rank\n");
    printf("8. Exit\n");
    printf("Enter Your Selection:\n");

    //check for valid input
    *p_num = get_valid_input();

    return *p_num; //returns a num between 1-8.
}

int ValidFilesForUnify(){ //פונקציה שאחראית לבדוק את תקינות הקלטים עבור אופציה 1
    int valid1 = 0;
    int valid2 = 0;
    FILE* File1 ;
    FILE* File2 ;
    char filename1[50], filename2[50];
    while (!valid1) { //בדיקת תקינות הקלט הראשון
        printf("Enter First File Name:\n");
        scanf("%49s", filename1);
        //if (strcmp(filename1, "hot.txt") == 0){
        File1 = fopen(filename1, "r");
        if (File1 != NULL){
            valid1 = 1;
        }
        else {
           printf("Error in opening file %s!\n",filename1);
       }
        while (getchar() != '\n'); //cleaning buffer
    }

    while (!valid2) { //בדיקת תקינות הקלט הראשון
        printf("Enter Second File Name:\n");
        scanf("%49s", filename2);
        //if (strcmp(filename1, "hot.txt") == 0){
        File2 = fopen(filename2, "r");
        if (File2 != NULL){
            valid2 = 1;
        }
        else {
            printf("Error in opening file %s!\n",filename2);
        }
        while (getchar() != '\n'); //cleaning buffer
    }
    return unifyDatabase(File1, File2); //הפעלת איחוד שני הקבצים התקינים שנקלטו
}

int unifyDatabase(FILE* fs , FILE* fw){
    int num_series = 0 ;
    FILE* output = fopen("series.txt", "w"); //פתיחת הקובץ החדש ריק
    if (output == NULL) {
        printf("Error in opening output file!\n"); //??????
        return 0;
    }
    char line1[200], line2[200];
    char name1[20], name2[20];
    int id1, id2;
    int seasons1, seasons2;
    char active1, active2;
    //קריאת שתי השורות הראשונות מכל קובץ
    int hasLine1 = fgets(line1,sizeof(line1),fs) != NULL;
    int hasLine2 = fgets(line2,sizeof(line2),fw) != NULL;
    //כל עוד יש לפחות שורה אחת שנקראה נמשיך לרוץ
    while (hasLine1 || hasLine2) {
        //הכנסת נתוני כל שורה למשתנים מתאימים
        if (hasLine1) {
            sscanf(line1,"%19[^,],%d,%d,%c",name1,&id1,&seasons1,&active1);
            // sscanf(line1,"%19[^,],%d,%d",name1,&id1,&seasons1);

        }
        if (hasLine2) {
            sscanf(line2,"%19[^,],%d,%d,%c",name2,&id2,&seasons2,&active2);
            // sscanf(line2,"%19[^,],%d,%d",name2,&id2,&seasons2);
        }

        //השוואה בין מספרי הזהות של כל סדרה שנקלטה בשורה הנוכחית
        //כתיבה לקובץ החדש לפי התנאים
        if (hasLine1 && (!hasLine2 || id1 < id2)) {
            if (active1 == 'Y') {
                // fprintf(output,"%s,%d,%d,%c\n",name1,id1,seasons1,active1);
                fprintf(output,"%s,%d,%d\n",name1,id1,seasons1);
                num_series++ ;
            }
            hasLine1 = fgets(line1,sizeof(line1),fs) != NULL;
        }

        else if (hasLine2 && (!hasLine1 || id2 < id1)) {
            if (active2 == 'Y') {
                // fprintf(output,"%s,%d,%d,%c\n",name2,id2,seasons2,active2);
                fprintf(output,"%s,%d,%d\n",name2,id2,seasons2);
                num_series++ ;
            }
            hasLine2 = fgets(line2, sizeof(line2), fw) != NULL;
        }

        else if (hasLine1 && hasLine2 && id1 == id2) {
            if (active1 == 'Y' && active2 == 'Y') {
                int maxSeasons = (seasons1 > seasons2) ? seasons1 : seasons2;
                // fprintf(output,"%s,%d,%d,%c\n",name1,id1,maxSeasons,'Y');
                fprintf(output,"%s,%d,%d\n",name1,id1,maxSeasons);
                num_series++ ;
            }
            else if (active1 == 'Y' && active2 == 'N') {
                // fprintf(output,"%s,%d,%d,%c\n",name1,id1,seasons1,active1);
                fprintf(output,"%s,%d,%d\n",name1,id1,seasons1);
                num_series++ ;
            }
            else if (active2 == 'Y' && active1 == 'N') {
                // fprintf(output,"%s,%d,%d,%c\n",name2,id2,seasons2,active2);
                fprintf(output,"%s,%d,%d\n",name2,id2,seasons2);
                num_series++ ;
            }
            hasLine1 = fgets(line1,sizeof(line1),fs) != NULL;
            hasLine2 = fgets(line2,sizeof(line2),fw) != NULL;
        }
    }
    fclose(fs);
    fclose(fw);
    fclose(output);

    printf("Unify Succeeded\n");
    return num_series; //החזרת מספר הסדרות שפעילות
}

serie** getUnifyDatabaseDetails(FILE* fs , int num_series){
    char line[200];
    serie** seriesData = NULL;
    seriesData = (serie**)malloc(num_series * sizeof(serie*));  //מערך דינאמי של סדרות
    if (seriesData == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    for (int i = 0; i < num_series; i++) {  //מעבר על כל הסדרות שבקובץ
        seriesData[i] = (serie*)malloc(sizeof(serie)); //הקצאה דינאמית לכל סדרה
        //מקרה של כשל בהקצאה
        if (seriesData[i] == NULL) {
            printf("Memory allocation failed!\n");
            for (int j = 0; j < i; j++) {
                free(seriesData[j]->watchingDetails);
                free(seriesData[j]);
            }
            free(seriesData);
            return NULL;
        }

        //קריאת שורה מהקובץ והכנסת הנתונים למערך הדינאמי
        fgets(line, sizeof(line), fs);
        //sscanf(line, "%19[^,],%d,%d,%c", seriesData[i]->SerieName, &seriesData[i]->ID, &seriesData[i]->NumSeasons, &seriesData[i]->active);
        sscanf(line, "%19[^,],%d,%d", seriesData[i]->SerieName, &seriesData[i]->ID, &seriesData[i]->NumSeasons);
        seriesData[i]->active = 'Y';
        seriesData[i]->rank = 0;
        seriesData[i]->watchingDetails = (int*)malloc(seriesData[i]->NumSeasons * sizeof(int));
        if (seriesData[i]->watchingDetails == NULL) { //מקרה של כשל בהקצאה
            printf("Memory allocation failed!\n");
            for (int j = 0; j <= i; j++) {
                if (j < i) free(seriesData[j]->watchingDetails);
                free(seriesData[j]);
            }
            free(seriesData);
            return NULL;
        }
        for (int j = 0; j < seriesData[i]->NumSeasons; j++) { //איפוס מערך נתוני הצפייה
            seriesData[i]->watchingDetails[j] = 0;
        }
    }

    return seriesData;  //החזרת המערך הדינאמי של הסדרות
}

void printSeriesList(serie** seriesData, int num_series) {
    printf("Series List\n");
    for (int i = 0; i < num_series; i++) {   //מעבר על כל הסדרות והדפסתם לפי הפורמט
        printf("%03d-%s(%d)\n",seriesData[i]->ID,seriesData[i]->SerieName,seriesData[i]->NumSeasons);
    }
    printf("\n");
}

int get_valid_serieCode(serie** seriesData, int num_series) {
    // returns the valid input.
    char buffer[10000];
    int serieCode;

    while (1) {
        //flushStdin();
        // gets a full row of input from the user - checks if the input is legal.
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            // Either there is an input error or we reached EOF before we received anything.
            printf("Wrong serie code, try again:");
            continue;  //back for another input
        }

        if (buffer[0] == ' ' || buffer[0] == '\t' || buffer[0] == '\n') {
            printf("Wrong serie code, try again:");
            continue;
        }

        // trying to convert the input to an integer
        char extra;
        if (sscanf(buffer, "%d %c", &serieCode, &extra) != 1) {
            // if there is another char after the integer, not including spaces, it is an illegal input.
            printf("Wrong serie code, try again:");
            continue; //back for another input
        }

        // the input is integer. is it in the range?
        if (serieCode >= 0 && serieCode <= 999) {
            for (int i = 0; i < num_series; i++) {
                if (seriesData[i]->ID == serieCode)
                    return serieCode; // valid input
            }

        }
        printf("Wrong serie code, try again:");
    }
}

int get_valid_seasonNumber(int num_seasons) {
    // returns the valid input.
    char buffer[10000];
    int seasonNum;

    while (1) {
        //flushStdin();
        // gets a full row of input from the user - checks if the input is legal.
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            // Either there is an input error or we reached EOF before we received anything.
            printf("Wrong season number, try again:");
            continue;  //back for another input
        }

        if (buffer[0] == ' ' || buffer[0] == '\t' || buffer[0] == '\n') {
            printf("Wrong season number, try again:");
            continue;
        }

        // trying to convert the input to an integer
        char extra;
        if (sscanf(buffer, "%d %c", &seasonNum, &extra) != 1) {
            // if there is another char after the integer, not including spaces, it is an illegal input.
            printf("Wrong season number, try again:");
            continue; //back for another input
        }

        // the input is integer. is it in the range?
        if (seasonNum >= 1 && seasonNum <= num_seasons) {
            return seasonNum; // valid input
            }
        printf("Wrong season number, try again:");
    }
}

void addWatchingDetails(serie** seriesData, int num_series) {
    int serieCode, seasonNum;
    /*
    int found = 0;
    int validSeason = 0;
    int scanResult;
    char buffer[100];
    */
    serie* selectedSerie = NULL;
    printf("Insert Serie Code:");
    serieCode = get_valid_serieCode(seriesData, num_series);
    for (int i = 0; i < num_series; i++)  //חיפוש הסדרה במערך הסדרות
        if (seriesData[i]->ID == serieCode)
            selectedSerie = seriesData[i];

    /*
    while (!found) {
        scanResult = scanf("%d", &serieCode); //קליטת מספר סדרה מהמשתמש
        if (scanResult != 1) { //מקרה של קלט לא תקין
            scanf("%s", buffer);
            printf("Wrong serie code, try again:");
            continue;
        }
        for (int i = 0; i < num_series; i++) { //חיפוש הסדרה במערך הסדרות
            if (seriesData[i]->ID == serieCode) {
                found = 1;
                selectedSerie = seriesData[i];
                break;
            }
        }
        if (!found) { //מקרה בו לא מצאנו את הסדרה במערך
            printf("Wrong serie code, try again:");
        }
    }
    */

    printf("Insert Season Number (1 - %d):", selectedSerie->NumSeasons);
    seasonNum = get_valid_seasonNumber(selectedSerie->NumSeasons);

    /*
    while (!validSeason) {
         scanResult = scanf("%d", &seasonNum); //קליטת מספר עונה מהמשתמש

        if (scanResult != 1) { //מקרה של קלט לא תקין
            scanf("%s", buffer);
            printf("Wrong season number, try again:");
            continue;
        }

        if (seasonNum >= 1 && seasonNum <= selectedSerie->NumSeasons) { //בדיקה שמספר העונה בטווח
            validSeason = 1;
        }
        else { //במקרה ומספר העונה לא בטווח
            printf("Wrong season number, try again:");
        }
    }
    */

    selectedSerie->watchingDetails[seasonNum - 1]++; //מספר הצפיות בכל עונה
    selectedSerie->rank++; //רייטינג

    FILE* fw = fopen("watching.txt", "a");
    if (fw == NULL) {
        printf("Error opening watching.txt file!\n");
        return;
    }

    fprintf(fw, "%03d,%d\n", serieCode, seasonNum);
    fclose(fw);

    printf("series: %d, season: %d new watch added!\n", serieCode, seasonNum);
}

void printWatchingDetails() {
    FILE* fw = fopen("watching.txt", "r");
    if (fw == NULL) {
        printf("Error opening watching.txt file!\n");
        return;
    }

    printf("Watching Details\n");
    char line[100];
    int serieCode, seasonNum;
    //מעבר על הקובץ והדפסת נתוני הצפייה לפי הפורמט
    while (fgets(line, sizeof(line), fw) != NULL) {
        sscanf(line, "%d,%d", &serieCode, &seasonNum);
        printf("Series Code:%03d, Season Number:%d\n", serieCode, seasonNum);
    }
    fclose(fw);
}

void printSeriesByRank(serie** seriesData, int num_series) {
    //הקצאה דינאמית של מערך סדרות חדש - מערך עזר
    serie** sortedSeries = (serie**)malloc(num_series * sizeof(serie*));
    if (sortedSeries == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    //העתקת מצביעים למערך הערך
    for (int i = 0; i < num_series; i++) {
        sortedSeries[i] = seriesData[i];
    }

    //מיון בועות לפי הדירוג - בסדר יורד, ואז לפי קוד הסדרה - בסדר עולה
    for (int i = 0; i < num_series - 1; i++) {
        for (int j = 0; j < num_series - i - 1; j++) {
            if (sortedSeries[j]->rank < sortedSeries[j + 1]->rank ||
                (sortedSeries[j]->rank == sortedSeries[j + 1]->rank &&
                 sortedSeries[j]->ID > sortedSeries[j + 1]->ID)) {
                serie* temp = sortedSeries[j];
                sortedSeries[j] = sortedSeries[j + 1];
                sortedSeries[j + 1] = temp;
                 }
        }
    }

    int currentRank = -1;
    for (int i = 0; i < num_series; i++) {  //מעבר על כל הסדרות במערך העזר הממויין
        //הדפסת כותרת דירוג במידה והוא נראה בפעם הראשונה
        if (sortedSeries[i]->rank != currentRank) {
            currentRank = sortedSeries[i]->rank;
            printf("RANK %d\n", currentRank);
        }

        //הדפסת פרטי הסדרה
        printf("%03d-%s\n", sortedSeries[i]->ID, sortedSeries[i]->SerieName);

        //הדפסת פרטי הצפיות בכל עונה
        for (int j = 0; j < sortedSeries[i]->NumSeasons; j++) {
            printf("  Season %d: %d\n", j + 1, sortedSeries[i]->watchingDetails[j]);
        }
    }
    //שחרור זיכרון מערך העזר
    free(sortedSeries);
}

void makeSeriesFileSortedByRank(serie** seriesData, int num_series) {
    //הקצאה דינאמית של מערך סדרות חדש - מערך עזר
    serie** sortedSeries = (serie**)malloc(num_series * sizeof(serie*));
    if (sortedSeries == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    //העתקת מצביעים למערך הערך
    for (int i = 0; i < num_series; i++) {
        sortedSeries[i] = seriesData[i];
    }

    //מיון בועות לפי הדירוג - בסדר יורד, ואז לפי קוד הסדרה - בסדר עולה
    for (int i = 0; i < num_series - 1; i++) {
        for (int j = 0; j < num_series - i - 1; j++) {
            if (sortedSeries[j]->rank < sortedSeries[j + 1]->rank ||
                (sortedSeries[j]->rank == sortedSeries[j + 1]->rank &&
                 sortedSeries[j]->ID > sortedSeries[j + 1]->ID)) {
                serie* temp = sortedSeries[j];
                sortedSeries[j] = sortedSeries[j + 1];
                sortedSeries[j + 1] = temp;
                 }
        }
    }

    //פתיחת הקובץ החדש לכתיבה
    FILE* fw = fopen("seriesRank.txt", "w");
    if (fw == NULL) {
        printf("Error opening seriesRank.txt file for writing!\n");
        free(sortedSeries);
        return;
    }

    //כתיבת הסדרות לקובץ החדש
    for (int i = 0; i < num_series; i++) {
        //כתיבת פרטי הסדרה בפורמט
        fprintf(fw, "%03d(Rank:%d)-%s\n",
                sortedSeries[i]->ID,
                sortedSeries[i]->rank,
                sortedSeries[i]->SerieName);
    }
    fclose(fw);
    free(sortedSeries);
    //printf("seriesRank.txt file created successfully!\n");  //???????????????
}

void freeMemory(serie** seriesData, int num_series) {
    //שחרור הזיכרון עבור כל סדרה
    for (int i = 0; i < num_series; i++) {
        if (seriesData[i] != NULL) {
            //שחרור מערך הצפיות של הסדרה
            if (seriesData[i]->watchingDetails != NULL) {
                free(seriesData[i]->watchingDetails);
            }
            free(seriesData[i]);  //שחרור מבנה הסדרה עצמו
        }
    }
    free(seriesData);    //שחרור מערך המצביעים לסדרות
    printf("End of The Program.\n");  //???????????????
}
