#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define CSV_FILE       "madridrestaurants.csv"  // CSV constant filename that we will keep using
#define NAME_LEN       100                // max length of name of the restaurant
#define LOC_LEN        200                // max length of location of the restaurant
#define CUISINE_LEN    100                // max length of cuisine type
#define LINK_LEN       500                // max length of URL 
#define BUFFER_SIZE    512                // general input buffer size

// Restaurant structure
struct Restaurant {
    char name[ NAME_LEN ] ;            // restaurant name
    char location[ LOC_LEN ] ;         // restaurant address or location
    char cuisine[ CUISINE_LEN ] ;      // type of cuisine
    char maps_link[ LINK_LEN ] ;       // Google Maps link, optional
    char review_link[ LINK_LEN ] ;     // review link, optional
    int  rating ;                      // integer rating 0-5
    int  average_price ;               // integer average price
};

struct Restaurant data_base[ 1000000 ] ; // array to store entries in memory
int count ; // we use count to know the size of the database at every moment
// Save data_base array back to CSV 
void save_csv() {
    FILE *fp ;

    fp = fopen( CSV_FILE, "w" ) ;
    if( fp == NULL ){
        printf( "Error: cannot open %s for writing.\n", CSV_FILE ) ;
        return ;
    }

    for( int i = 0 ;  i < count ;  i ++ ){
        fprintf( fp,
            "%s,%s,%s,%s,%s,%d,%d\n",
            data_base[ i ].name,
            data_base[ i ].location,
            data_base[ i ].cuisine,
            ( data_base[ i ].maps_link[ 0 ] != '\0' ) ? data_base[ i ].maps_link : "-",
            ( data_base[ i ].review_link[ 0 ] != '\0' ) ? data_base[ i ].review_link : "-",
            data_base[ i ].rating,
            data_base[ i ].average_price
        );
    }

    fclose( fp );
    printf( "Data saved to %s.\n", CSV_FILE );
}
// Remove newline from end of string to ensure there is no stupid mistakes 
void remove_newline( char *s ) {
    int len = strlen( s ) ;
    if( len > 0  &&  s[ len - 1 ] == '\n' ){
        s[ len - 1 ] = '\0';
    }
    return ; 
} 
// Check for special commands STOP!!! 
void check_special( char *input ) {
    if( strcmp( input, "STOP!!!" ) == 0 ){
        save_csv() ; 
        printf( "Goodbye!\n" ) ;
        exit( 0 ) ;
    }
    return ;
}

// get data from CSV into data_base array 
void load_csv() {
    FILE *fp ;
    char line[ BUFFER_SIZE ] ;

    fp = fopen( CSV_FILE, "r" ) ;
    if( fp == NULL ){
        count = 0 ;   // no file yet
        return ;
    }

    // we enter data line by line
    // in each line restaurant name, cusine and etc is seperated by commas
    // thus we use the strcpy to find the parts of the strings between the commas

    count = 0 ;
    while( fgets( line, BUFFER_SIZE, fp ) != NULL ){
        remove_newline( line );
        
        // split line by commas
        char *tok = strtok( line, "," ) ;
        if( tok != NULL ) strcpy( data_base[ count ].name , tok ) ;
        tok = strtok( NULL, "," ) ;
        if( tok != NULL ) strcpy( data_base[ count ].location , tok ) ;
        tok = strtok( NULL, "," ) ;
        if( tok != NULL  ) strcpy( data_base[ count ].cuisine , tok ) ;
        tok = strtok( NULL, "," ) ;
        // As mentioned, some fields are optional, so we take into account that here 
        if( tok != NULL  &&  tok[ 0 ] != '-' ) strcpy( data_base[ count ].maps_link , tok ) ;
        else data_base[ count ].maps_link[ 0 ] = '\0' ;
        tok = strtok( NULL, "," ) ;
        if( tok != NULL  &&  tok[ 0 ] != '-' ) strcpy( data_base[ count ].review_link , tok ) ;
        else data_base[ count ]. review_link[ 0 ] = '\0' ;
        tok = strtok( NULL, "," ) ; if( tok != NULL ) data_base[ count ].rating = atoi( tok ) ; // atoi converts string to integer 
        tok = strtok( NULL, "," ) ; if( tok != NULL ) data_base[ count ].average_price = atoi( tok ) ;
        count ++ ; 
    }
    
    // close the input stream from the CSV file
    fclose( fp );
}

// Prompt user for a string (mandatory or optional) 
void  prompt_string( char *msg , char *dest , int len , int mandatory ){
    // we just use this area of the code to make sure we do not write a seperate function for every different type of request 
    // the *msg and mandatory fields, give us the option of reusing this chunk of code for every time we are asking the user for a string input
    // *dest -- just returns the answer we got from this interaction with the user 
    char buf[ BUFFER_SIZE ];

    while( 1 ){
        // we keep the loop running untill we get an acceptabe input from the user 
        printf( "%s", msg ) ;
        if( fgets( buf, BUFFER_SIZE, stdin ) == NULL ) continue ;
        remove_newline( buf ) ;

        // check if this asks us to stop 
        check_special( buf ) ;

        if( mandatory == 0 && buf[ 0 ] == '-' ){
            dest[ 0 ] = '\0' ;
            break ;
        }
        // if the user just clicked on enter- we ask it to input the field again
        if( strlen( buf ) == 0 ){
            printf( "This field is mandatory.\n" ) ;
            continue ;
        }
        // we copy the input into the dest - string that will be used after this program breaks 

        strncpy( dest , buf , len ) ; 
        dest[ len - 1 ] = '\0';
        break ;
    }
}

// Prompt user for an integer 
int  prompt_int( char *msg ) {
    char buf[ BUFFER_SIZE ], extra ;
    int val ;

    while( 1 ){
        // we keep the loop running untill we get an acceptable input from the user 
        printf( "%s", msg );
        if ( fgets( buf, BUFFER_SIZE, stdin ) == NULL ) continue ;

        remove_newline( buf ) ;
        // check if user want to stop the program
        check_special( buf ) ;

        // this returns 1 only if there is an integer in the input, thus its good to use and to check 
        if( sscanf( buf, "%d %c", &val, &extra ) == 1 ){
            if( strcmp( msg, "Enter Rating 0-5 (mandatory): " ) == 0 ){
                if( val < 0 || val > 5 ){
                    printf( "Invalid number. Please enter between 0 and 5 only.\n" ) ;
                    continue ;
                }
            }
            return val ;
        }
        printf( "Invalid number. Please enter digits only.\n" ) ;
    }
}
int  get_int() {
    char buf[ BUFFER_SIZE ], extra ;
    int val ;
    while( 1 ){
        if ( fgets( buf, BUFFER_SIZE, stdin ) == NULL ) continue ;
        remove_newline( buf ) ;
        check_special( buf ) ;
        // this returns 1 only if there is an integer in the input, thus its good to use and to check 
        if( sscanf( buf, "%d %c", &val, &extra ) == 1 ){
            return val ;
        }
        printf( "Invalid number. Please enter digits only.\n" ) ;
    }
}

// Find restaurant by name
int find_restaurant( char *name ){
    for( int i = 0 ; i < count ;  i ++ ){
        if( strcmp( data_base[ i ].name , name ) == 0 ){
            return i ;
        }
    }
    // if we did not find it 
    return -1 ;
}
// Add a new restaurant 
void add_restaurant() {

    printf( "If you misclicked and want to go back to previous step input 1 else 0: " ) ;
    int x = get_int() ;
    if( x == 1 ) return ; 

    struct Restaurant r ;

    printf( "\n Add New Restaurant \n" ) ;
    prompt_string( "Enter Name (mandatory): " , r.name , NAME_LEN , 1 ) ;
    while( 1 ){
        // because we use names of the restaurants to edit information later on (and some other functionalities)
        // we check if any other restaurant already has this name, and if they do, we ask for a new name
        int x = find_restaurant( r.name ) ; 
        if( x == -1 ) break ; 
        printf( "There already exists a restaurant with this name, give us a different one\n" ) ;
        prompt_string( "Enter Name (mandatory): " , r.name , NAME_LEN , 1 ) ;
    }
    prompt_string( "Enter Location/Address (mandatory): " , r.location , LOC_LEN , 1 ) ;
    prompt_string( "Enter Cuisine Type (mandatory): " , r.cuisine ,     CUISINE_LEN , 1 ) ;
    prompt_string( "Enter Maps link or '-' to skip: " , r.maps_link ,   LINK_LEN , 0 ) ;
    prompt_string( "Enter Review link or '-' to skip: " , r.review_link , LINK_LEN , 0 ) ;
    r.rating = prompt_int( "Enter Rating 0-5 (mandatory): " ) ;
    r.average_price = prompt_int( "Enter Avg Price in Euros (mandatory): " ) ;

    printf( "If you want to save this restaurant input 1 else 0: " ) ;
    int y = get_int() ; 
    if( y == 0 ) return ; 
    // btw, we only save info about the restaurant if everything gets to the end, so if the user inputs all the info
    // if they stop in the middle, we do not save the restaurant 

    data_base[ count ] = r ;
    count ++ ;

    printf( "If you want to update the database file now (just to be safe, we also update it regularly) with the new information input 1 else 0: " ) ;
    y = get_int() ; 
    // In here, we also automatically save updates in case count is divisable by 5. This way, we are efficiently not always saving the new data
    // but also saving it enough to make sure that in case the program crashes we do not lose much data. 
    if( y == 1 || count % 5 == 0 ){
        save_csv(); 
    }  
    return ; 
}

// Edit an existing restaurant 
int counter_edits = 0 ;
// We use this counter to make sure we update the database CSV automatically after every 5 editions
void  edit_restaurant(){

    printf( "If you misclicked and want to go back to previous step input 1 else 0: " ) ;
    int x = get_int() ;
    if( x == 1 ) return ; 

    char name[ NAME_LEN ] ;
    printf( "\nEdit Restaurant\n" );
    prompt_string( "Enter Name to edit (mandatory): ", name, NAME_LEN, 1 );
    int idx = find_restaurant( name );
    if( idx == -1 ){
        printf( "Restaurant not found.\n" ) ;
        return ;
    }
    struct Restaurant r ;
    // we do not allow users to change restaurant names 
    printf( "Editing '%s'. Re-enter fields:\n" , name ) ;
    strcpy( r.name , name ) ;
    prompt_string( "New Location (mandatory): " , r.location , LOC_LEN , 1 ) ;
    prompt_string( "New Cuisine (mandatory): " , r.cuisine , CUISINE_LEN , 1 ) ;
    prompt_string( "New Maps link or '-' to skip: " , r.maps_link , LINK_LEN , 0 ) ;
    prompt_string( "New Review link or '-' to skip: " , r.review_link , LINK_LEN , 0 ) ;
    r.rating = prompt_int( "New Rating 0-5: " ) ;
    r.average_price = prompt_int( "New Avg Price: " ) ;

    // we only update if during the function calls above, the user never used STOP!!! 
    // So its only now that we update data_base:
    data_base[ idx ] = r ;
    counter_edits ++ ; 

    printf( "If you want to update the database file now (just to be safe, we also update it regularly) with the new information input 1 else 0: " ) ;
    int y = get_int() ; 
    // In here, we also automatically save updates in case count is divisable by 5. This way, we are efficiently not always saving the new data
    // but also saving it enough to make sure that in case the program crashes we do not lose much data. 
    if( y == 1 || counter_edits % 5 == 0 ){
        save_csv(); 
    }  
    return ; 
}

// Show search results in as a beautiful grid 
void show_results( int indices[], int found ) {
    printf( "\nResults (%d found):\n", found ) ;
    printf( "#   Name      Cuisine      Rate Price\n" );
    printf( "-----------------------------------------------------\n" );
    for( int i = 0;  i < found ;  i ++ ){
        int  k = indices[ i ] ;
        printf( "%d. %s - %s - %d - %d\n",
            i+1,
            data_base[ k ].name,
            data_base[ k ].cuisine,
            data_base[ k ].rating,
            data_base[ k ].average_price
        );
    }
    return ; 
}
int  showName = 0 , showLoc = 0 , showCuisine = 0 , showRating = 0 , showPrice = 0 ;
int indices[ 1000000 ] , found = 0 ;

void show_list(){
    // print the header
    printf( "\nHere are the restaurants according to your specified details:\n" );
    printf( "\n# " ) ;
    if( showName == 1 ) printf( "| %s ", "Name" ) ;
    if( showLoc == 1 ) printf( "   | %s ", "Location" ) ;
    if( showCuisine == 1 ) printf( "   | %s ", "Cuisine" ) ;
    if( showRating == 1 ) printf( "   | %s ", "Rating" ) ;
    if( showPrice == 1 ) printf( "   | %s ", "Price" ) ;
    printf( "\n" ) ;

    // print the info
    for( int i = 0 ;  i < found ;  i ++ ){
        int k = indices[ i ] ;
        printf( "  %d ", i + 1 ) ;
        if( showName == 1 ) printf( "|    %s ", data_base[ k ].name ) ;
        if( showLoc == 1 ) printf( "|    %s ", data_base[ k ].location ) ;
        if( showCuisine == 1 ) printf( "|    %s ", data_base[ k ].cuisine ) ;
        if( showRating == 1 ) printf( "|    %d ", data_base[ k ].rating ) ;
        if( showPrice == 1 ) printf( "|    %d ", data_base[ k ].average_price ) ;
        printf( "\n" ) ;
    }
    return ; 
}

// Read/search mode. In here, we search based on users criteria 
void  read_mode() {
    
    printf( "If you misclicked and want to go back to previous step input 1 else 0: " ) ;
    int x = get_int() ;
    if( x == 1 ) return ; 

    if( count == 0 ){
        printf( "Database is empty.\n" ) ;
        return ;
    }

    printf( "\n Search Restaurants \n" ) ;
    printf("How would you like to search?\n");
    printf("  0 - By Name Prefix (e.g. 'Ra' matches 'Rayén Vegano')\n");
    printf("  1 - By Cuisine Type (exact match, e.g. 'Vegan')\n");
    printf("  2 - By Minimum Rating (e.g. show 4+ star places)\n");
    printf("  3 - By Maximum Average Price (e.g. under 15 euros)\n");

    int choice = prompt_int( "Choose criterion (0-3): " ) ;
    char buf[ BUFFER_SIZE ] ;
     found = 0 ;

    if( choice == 0 ){
        prompt_string( "Enter Name prefix: " , buf , BUFFER_SIZE , 1 ) ;
        for( int i = 0 ;  i < count ;  i ++ ){

            // if it is longer than the actual name the skip because it physically can not be a substring  
            if( strlen( buf ) > strlen( data_base[ i ].name ) ) continue ;

            if( strncmp( data_base[ i ].name , buf , strlen( buf ) ) == 0 ){
                indices[ found++ ] = i ;
            }
        }
    }
    else if( choice == 1 ){
        prompt_string( "Enter Cuisine: " , buf , BUFFER_SIZE , 1 ) ;
        for( int i = 0 ;  i < count ;  i ++ ){
            if( strcmp( data_base[ i ].cuisine , buf ) == 0  ){
                indices[ found++ ] = i ;
            }
        }
    }
    else if( choice == 2 ){
        int minr = prompt_int( "Enter minimum rating: " ) ;
        for( int i = 0 ;  i < count ;  i ++ ){
            if( data_base[ i ].rating >= minr ){
                indices[ found++ ] = i ;
            }
        }
    }
    else if( choice == 3 ){
        int maxp = prompt_int( "Enter maximum price: " ) ;
        for( int i = 0;  i < count ;  i ++ ){
            if( data_base[ i ].average_price <= maxp ){
                indices[ found++ ] = i ;
            }
        }
    }
    else {
        printf( "Invalid choice. Returning to main menu.\n" );
        return ;
    }

    if( found == 0 ){
        printf( "No matches found.\n" ) ;
        return ;
    }

    // ask which fields to display
    printf("\nWhich fields would you like to display in the search results?\n");
    printf("Answer with 'y' for yes or any other key for no.\n");
    char ans[ 4 ] ;
    showName = 0 , showLoc = 0 , showCuisine = 0 , showRating = 0 , showPrice = 0 ;
    printf( "Show Name? ") ; fgets( ans , 4 , stdin ) ; showName = ( ans[ 0 ] == 'Y' || ans[ 0 ] == 'y' ) ;
    printf( "Show Location? ") ; fgets( ans , 4 , stdin ) ; showLoc = ( ans[ 0 ] == 'Y' || ans[ 0 ] == 'y' ) ;
    printf( "Show Cuisine? ") ; fgets( ans , 4 , stdin ) ; showCuisine = ( ans[ 0 ] == 'Y' || ans[ 0 ] == 'y' ) ;
    printf( "Show Rating? ") ; fgets( ans , 4 , stdin ) ; showRating = ( ans[ 0 ] == 'Y' || ans[ 0 ] == 'y' ) ;
    printf( "Show Price? ") ; fgets( ans , 4 , stdin ) ; showPrice = ( ans[ 0 ] == 'Y' || ans[ 0 ] == 'y' ) ;

    show_list() ; 
    
    printf( "If you would now like to go back to the main menu input 1 else 0: " ) ;
    x = get_int() ;
    if( x == 1 ) return ; 
    
    // allow detailed view
    while( 1 ){
        int sel = prompt_int( "\nEnter number for details of the specific restaurant's number you liked or 111111111 to return to return to the main Menu : " ) ;
        if( sel == 111111111 ) return ;
        if( sel >= 1  &&  sel <= found ){
            // we use sel - 1, because the user inputs numbers from 1 to the number of restaurans
            // and the indices array itself is frlm 0 to (number of resturants - 1)
            int idx = indices[ sel - 1 ] ;
            printf( "\nDetails for '%s':\n", data_base[ idx ].name ) ;
            printf( "Location : %s\n", data_base[ idx ].location ) ;
            printf( "Cuisine : %s\n", data_base[ idx ].cuisine ) ;
            printf( "Google Maps : %s\n", data_base[ idx ].maps_link[ 0 ] ? data_base[ idx ]. maps_link : "(none)" ) ;
            printf( "Review Link : %s\n", data_base[ idx ].review_link[ 0 ] ? data_base[ idx ]. review_link : "(none)" ) ;
            printf( "Rating : %d\n", data_base[ idx ].rating ) ;
            printf( "Average price : %d\n", data_base[ idx ].average_price ) ;

            printf( "If you would now like to see again the whole list of restaurants you searched for before input 1 else 0: " ) ;
            int x = get_int() ;
            if( x == 1 ) show_list() ; 

            printf( "If you would now like to go back to the main menu input 1 else 0: " ) ;
            x = get_int() ;
            if( x == 1 ) return ; 

        }
        else {
            printf( "Invalid selection.\n" );
        }
    }
}

// Main menu and entry point of the program 
int main() {
    // get database 
    load_csv() ;
    while( 1 ){
        // we keep the loop untill the user wants to stop
        printf( "\n=== Restaurant Manager ===\n" ) ;
        printf( "Please choose an option:\n") ;
        printf( "  0 - Save Mode (Add or Edit Restaurants)\n" ) ;
        printf( "  1 - Search Mode (Find and View Restaurants)\n" ) ;
        printf( "Type 'STOP!!!' anytime (except when the we are asking for integers) to save and exit.\n" ) ;
        int mode = prompt_int( "Enter mode (0 or 1): " ) ;

        if( mode == 0 ){
            printf( "\n--- Save Mode ---\n" ) ;
            printf( "What would you like to do?\n" ) ;
            printf( "  0 - Add a New Restaurant Entry\n" ) ;
            printf( "  1 - Edit an Existing Restaurant by Name\n" ) ;
            printf( "  2 - Go back to the main Menu \n" ) ;
            int choice = prompt_int( "Enter 0 or 1 or 2: " ) ;
            if( choice == 0 ) add_restaurant() ;
            else if( choice == 1 ) edit_restaurant() ;
            else printf( "Returning to main menu.\n" ) ;
        }
        else if( mode == 1 ){
            read_mode() ;
        }
        else {
            printf( "Invalid mode. Please enter 0 or 1.\n" ) ;
        }
    }
    return 0 ;
}