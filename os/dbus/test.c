#include<stdio.h>
#include <dbus/dbus.h>       // for dbus_*   
//#include <dbus/dbus-glib.h> 
#include <stdbool.h>
#include<stdlib.h>
int main (void){


DBusError err;
DBusConnection* connection;  

int ret; 

// initialise the errors // 
dbus_error_init(&err);
// if TRUE an errore has occurred...//
if (dbus_error_is_set(&err) == true){
    fprintf(stderr,"Connection Error (%s)\n",   
                err.message); 
    dbus_error_free(&err);
}
if(NULL == connection){
    connection = NULL; 
    return EXIT_FAILURE; 
    }
return 0;


}
