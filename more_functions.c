#include "more_functions.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#include "helpers.h"
#include "parson.h"
#include "requests.h"

char *extract_cookie(char *response) {
    char *cookie_start = strstr(response, "Set-Cookie:");
    if (!cookie_start) return NULL;

    char *cookie_end = strstr(cookie_start, ";");
    if (!cookie_end) return NULL;

    cookie_start += strlen("Set-Cookie:");
    int len = cookie_end - cookie_start;
    char *cookie = calloc(len + 1, sizeof(char));
    strncpy(cookie, cookie_start, len);
    cookie[len] = '\0';

    return cookie;
}

char *save_jwt_token(char *response) {
    char *token_start = strstr(response, "\"token\":\"");
    if (!token_start) return NULL;
    
    token_start += strlen("\"token\":\"");
    char *token_end = strstr(token_start, "\"");
    if (!token_end) return NULL;
    
    int len = token_end - token_start;
    char *token = calloc(len + 1, sizeof(char));
    strncpy(token, token_start, len);
    token[len] = '\0';
    
    return token; 
}

char *get_response(char *message) {
    char *response;
    int sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);

    send_to_server(sockfd, message);

    response = receive_from_server(sockfd);
    close_connection(sockfd);
    free(message);
    return response;
}

void get_error_message(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");

    JSON_Value *root_value = json_parse_string(json_body);

    JSON_Object *root_object = json_value_get_object(root_value);
    const char *message = json_object_get_string(root_object, "error");

    printf("EROARE: %s\n", message);

    json_value_free(root_value);
}

void get_users(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *root_object = json_value_get_object(root_value);
    JSON_Array *users_array = json_object_get_array(root_object, "users");

    size_t count = json_array_get_count(users_array);

    printf("SUCCESS: Lista utilizatorilor\n");
    for (size_t i = 0; i < count; i++) {
        JSON_Object *user = json_array_get_object(users_array, i);
        int id = json_object_get_number(user, "id");
        const char *username = json_object_get_string(user, "username");
        const char *password = json_object_get_string(user, "password");

        printf("#%d: %s:%s\n", id, username, password);
    }
    json_value_free(root_value);
}

void get_movies(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *root_object = json_value_get_object(root_value);
    JSON_Array *movies_array = json_object_get_array(root_object, "movies");

    size_t count = json_array_get_count(movies_array);

    for (size_t i = 0; i < count; i++) {
        JSON_Object *movie = json_array_get_object(movies_array, i);
        int id = json_object_get_number(movie, "id");
        const char *title = json_object_get_string(movie, "title");

        printf("#%d: %s\n", id, title);
    }
    json_value_free(root_value);
}

void get_movie(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *movie = json_value_get_object(root_value);

    printf("SUCCESS: Detalii film\n");

    const char *title = json_object_get_string(movie, "title");
    printf("title: %s\n", title);
    int year = json_object_get_number(movie, "year");
    printf("year: %d\n", year);
    const char *description = json_object_get_string(movie, "description");
    printf("description: %s\n", description);
    const char *rating_str = json_object_get_string(movie, "rating");
    double rating = atof(rating_str);
    printf("rating: %.1lf\n", rating);

    json_value_free(root_value);
}

void get_collections(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *root_object = json_value_get_object(root_value);
    JSON_Array *collections_array =
        json_object_get_array(root_object, "collections");

    size_t count = json_array_get_count(collections_array);

    printf("SUCCESS: Lista colecțiilor\n");
    for (size_t i = 0; i < count; i++) {
        JSON_Object *collection = json_array_get_object(collections_array, i);
        int id = json_object_get_number(collection, "id");
        const char *title = json_object_get_string(collection, "title");

        printf("#%d: %s\n", id, title);
    }
    json_value_free(root_value);
}

void get_collection(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *collection = json_value_get_object(root_value);

    printf("SUCCESS: Detalii colecție\n");
    const char *title = json_object_get_string(collection, "title");
    printf("title: %s\n", title);
    const char *owner = json_object_get_string(collection, "owner");
    printf("owner: %s\n", owner);

    get_movies(response);
    
    json_value_free(root_value);
}

int extract_collection_id(char *response) {
    const char *json_body = strstr(response, "\r\n\r\n");
    JSON_Value *root_value = json_parse_string(json_body);
    JSON_Object *root_object = json_value_get_object(root_value);

    int collection_id = json_object_get_number(root_object, "id");

    json_value_free(root_value);
    return collection_id;
}

char *add_movie(char *path, char *jwt_token, int movie_id) {
    char body[512];
    sprintf(body, "{\"id\":%d}", movie_id);
    char *body_data[] = {body};

    char *message = compute_post_request(HOST, path, "application/json",
                                         body_data, 1, NULL, 1, jwt_token);
    return get_response(message);
}