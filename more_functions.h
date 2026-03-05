#define HOST "63.32.125.183"
#define PORT 8081

char *extract_cookie(char *response);
char *save_jwt_token(char *response);

char* get_response (char *message);
void get_error_message(char *response);
void get_users(char *response);
void get_movies(char *response);
void get_movie(char *response);
void get_collections(char *response);
void get_collection(char *response);
int extract_collection_id(char *response);
char* add_movie(char* path, char* jwt_token, int movie_id);