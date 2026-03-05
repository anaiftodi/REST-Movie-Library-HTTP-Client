#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <ctype.h>

#include "helpers.h"
#include "more_functions.h"
#include "requests.h"

char admin_cookie[1024] = "";
char user_cookie[1024] = "";
char jwt_token[1024] = "";

int main(int argc, char *argv[]) {
    char command[64];
    char *message, *response;
    
    printf("Introduceti comanda:\n");

    while (1) {
        scanf("%s", command);

        if (strcmp(command, "exit") == 0)
            break;

        else if (strcmp(command, "login_admin") == 0) {
            if (strlen(admin_cookie) != 0) {
                printf("EROARE: Adminul este deja logat.\n");
                continue;
            }

            char username[64], password[64];
            printf("username=");
            scanf("%s", username);
            printf("password=");
            scanf("%s", password);

            char body[512];
            sprintf(body, "{\"username\":\"%s\",\"password\":\"%s\"}", username, password);
            char *body_data[] = { body };

            message = compute_post_request(HOST, "/api/v1/tema/admin/login", "application/json", body_data, 1, NULL, 0, NULL);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Admin autentificat cu succes\n");

                char *cookie = extract_cookie(response);
                strcpy(admin_cookie, cookie);
                free(cookie);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "add_user") == 0) {
            char user[64], pass[64];

            while (getchar() != '\n');
            printf("username=");
            fgets(user, sizeof(user), stdin);
            user[strcspn(user, "\n")] = '\0';

            printf("password=");
            fgets(pass, sizeof(pass), stdin);
            pass[strcspn(pass, "\n")] = '\0'; 

            char body[512];
            sprintf(body, "{\"username\":\"%s\",\"password\":\"%s\"}", user,
                    pass);
            char *body_data[] = {body};

            char *cookies[] = {admin_cookie};
            message = compute_post_request(HOST, "/api/v1/tema/admin/users", "application/json", body_data, 1, cookies, 1, NULL);
            response = get_response(message);

            if (strstr(response, "201 CREATED") != NULL) {
                printf("SUCCESS: User adaugat cu succes\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_users") == 0) {
            char *cookies[] = { admin_cookie };
            message = compute_get_request(HOST, "/api/v1/tema/admin/users", NULL, NULL, cookies, 1);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                get_users(response);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "delete_user") == 0) {
            char username[64];
            printf("username=");
            scanf("%s", username);

            char *cookies[] = { admin_cookie };

            char path[256] = "/api/v1/tema/admin/users/";
            strcat(path, username);

            message = compute_delete_request(HOST, path, NULL, cookies, 1, NULL);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Utilizator șters\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "login") == 0) {
            if (strlen(user_cookie) != 0) {
                printf("EROARE: Sunteti deja logat.\n");
                continue;
            }

            char admin_user[64], user[64], pass[64];
            printf("admin_username=");
            scanf("%s", admin_user);
            printf("username=");
            scanf("%s", user);
            printf("password=");
            scanf("%s", pass);

            char body[512];
            sprintf(body, "{\"admin_username\":\"%s\",\"username\":\"%s\",\"password\":\"%s\"}", admin_user, user,
                    pass);
            char *body_data[] = {body};

            message = compute_post_request(HOST, "/api/v1/tema/user/login", "application/json", body_data, 1, NULL, 0, NULL);
            response = get_response(message);    

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Autentificare reușită\n");

                char *cookie = extract_cookie(response);
                strcpy(user_cookie, cookie);
                free(cookie);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_access") == 0) {
            char *cookies[] = { user_cookie };
            message = compute_get_request(HOST, "/api/v1/tema/library/access", NULL, NULL, cookies, 1);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Token JWT primit\n");

                char *token = save_jwt_token(response);
                strcpy(jwt_token, token);
                free(token);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_movies") == 0) {
            message = compute_get_request(HOST, "/api/v1/tema/library/movies", NULL, jwt_token, NULL, 0);
            response = get_response(message);
            
            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Lista filmelor\n");
                get_movies(response);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_movie") == 0) {
            char id[64];
            printf("id=");
            scanf("%s", id);

            char path[256] = "/api/v1/tema/library/movies/";
            strcat(path, id);

            message = compute_get_request(HOST, path, NULL, jwt_token, NULL, 0);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                get_movie(response);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "add_movie") == 0) {
            char title[64], description[64];
            int year;
            double rating;

            while (getchar() != '\n');
            printf("title=");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;

            printf("year=");
            scanf("%d", &year);
            
            while (getchar() != '\n');
            printf("description=");
            fgets(description, sizeof(description), stdin);
            description[strcspn(description, "\n")] = 0;

            printf("rating=");
            scanf("%lf", &rating);

            char body[512];
            sprintf(body, "{\"title\":\"%s\",\"year\":%d,\"description\":\"%s\",\"rating\":%lf}", 
                    title, year, description, rating);
            char *body_data[] = { body };

            message = compute_post_request(HOST, "/api/v1/tema/library/movies", "application/json", body_data, 1, NULL, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "201 CREATED") != NULL) {
                printf("SUCCESS: Film adăugat\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }
        
        else if (strcmp(command, "delete_movie") == 0) {
            char id[64];
            printf("id=");
            scanf("%s", id);

            char path[256] = "/api/v1/tema/library/movies/";
            strcat(path, id);

            message = compute_delete_request(HOST, path, NULL, NULL, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Film șters cu succes\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "update_movie") == 0) {
            char id[64];
            printf("id=");
            scanf("%s", id);

            char path[256] = "/api/v1/tema/library/movies/";
            strcat(path, id);

            char title[64], description[64];
            int year;
            double rating;

            while (getchar() != '\n');
            printf("title=");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;

            printf("year=");
            scanf("%d", &year);
            
            while (getchar() != '\n');
            printf("description=");
            fgets(description, sizeof(description), stdin);
            description[strcspn(description, "\n")] = 0;

            printf("rating=");
            scanf("%lf", &rating);

            char body[512];
            sprintf(body, "{\"title\":\"%s\",\"year\":%d,\"description\":\"%s\",\"rating\":%lf}", 
                    title, year, description, rating);
            char *body_data[] = { body };

            message = compute_put_request(HOST, path, "application/json", body_data, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Film actualizat\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_collections") == 0) {
            message = compute_get_request(HOST, "/api/v1/tema/library/collections", NULL, jwt_token, NULL, 0);
            response = get_response(message);
            
            if (strstr(response, "200 OK") != NULL) {
                get_collections(response);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "get_collection") == 0) {
            char id[64];
            printf("id=");
            scanf("%s", id);

            char path[256] = "/api/v1/tema/library/collections/";
            strcat(path, id);

            printf("%s\n", path);

            message = compute_get_request(HOST, path, NULL, jwt_token, NULL, 0);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                get_collection(response);
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "add_collection") == 0) {
            char title[64];
            int num_movies;
            
            while (getchar() != '\n');
            printf("title=");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;

            printf("num_movies=");
            scanf("%d", &num_movies);

            int movie_id[num_movies];

            for (int i = 0; i < num_movies; i++) {
                printf("movie_id[%d]=", i);
                scanf("%d", &movie_id[i]);
            }

            char body[512];
            sprintf(body, "{\"title\":\"%s\"}", title);
            char *body_data[] = { body };

            message = compute_post_request(HOST, "/api/v1/tema/library/collections", "application/json", body_data, 1, NULL, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "201 CREATED") != NULL) {
                int collection_id = extract_collection_id(response);
                char id[10];
                sprintf(id, "%d", collection_id);

                char path[256] = "/api/v1/tema/library/collections/";
                strcat(path, id);
                strcat(path, "/movies");

                for (int i = 0; i < num_movies; i++) {
                    char* ret = add_movie(path, jwt_token, movie_id[i]);

                    if (strstr(ret, "error") != NULL) {
                        get_error_message(ret);
                        break;
                    }
                }
                printf("SUCCESS: Colecție adăugată\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "add_movie_to_collection") == 0) {
            char collection_id[64];
            printf("collection_id=");
            scanf("%s", collection_id);

            char path[256] = "/api/v1/tema/library/collections/";
            strcat(path, collection_id);
            strcat(path, "/movies");

            int movie_id;
            printf("movie_id=");
            scanf("%d", &movie_id);

            response = add_movie(path, jwt_token, movie_id);

            if (strstr(response, "201 CREATED") != NULL) {
                printf("SUCCESS: Film adăugat în colecție\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "delete_movie_from_collection") == 0) {
            char collection_id[64];
            printf("collection_id=");
            scanf("%s", collection_id);

            char movie_id[64];
            printf("movie_id=");
            scanf("%s", movie_id);

            char path[256] = "/api/v1/tema/library/collections/";
            strcat(path, collection_id);
            strcat(path, "/movies/");
            strcat(path, movie_id);

            message = compute_delete_request(HOST, path, NULL, NULL, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Film șters din colecție\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "delete_collection") == 0) {
            char id[64];
            printf("id=");
            scanf("%s", id);

            char path[256] = "/api/v1/tema/library/collections/";
            strcat(path, id);

            message = compute_delete_request(HOST, path, NULL, NULL, 1, jwt_token);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Colecție ștearsă\n");
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else if (strcmp(command, "logout") == 0) {
            char *cookies[] = { user_cookie };
            message = compute_get_request(HOST, "/api/v1/tema/user/logout", NULL, NULL, cookies, 1);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Utilizator delogat\n");
                user_cookie[0] = 0;
                jwt_token[0] = 0;
            } else {
                get_error_message(response);
            }
        
            free(response);
        }

        else if (strcmp(command, "logout_admin") == 0) {
            char *cookies[] = {admin_cookie};
            message = compute_get_request(HOST, "/api/v1/tema/admin/logout", NULL, NULL, cookies, 1);
            response = get_response(message);

            if (strstr(response, "200 OK") != NULL) {
                printf("SUCCESS: Admin delogat\n");
                admin_cookie[0] = 0;
            } else {
                get_error_message(response);
            }

            free(response);
        }

        else {
            printf("Comandă necunoscută.\n");
        }
    }

    return 0;
}
