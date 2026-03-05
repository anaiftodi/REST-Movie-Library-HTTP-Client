# PCom HTTP Client
Server REST API pentru gestionarea unei biblioteci de filme.

## Funcționalități

### Autentificare

- **`login_admin`**  
  Autentifică un administrator.  
  **Input:**
    username=<nume_admin>
    password=<parola\>

    **Output:**  
    - `SUCCESS: Admin autentificat cu succes`  
    - Mesaj de eroare în caz contrar

- **`login`**  
    Autentifică un utilizator.  
    **Input:**
    admin_username=<admin\>
    username=<user\>
    password=<parola\>

    **Output:**  
    - `SUCCESS: Autentificare reușită`  
    - Mesaj de eroare

- **`get_access`**  
    Obține token-ul JWT.  
    **Output:**  
    - `SUCCESS: Token JWT primit`  
    - Mesaj de eroare

### Funcționalități Administrator

- **`add_user`**  
    Creează un nou utilizator.  
    **Input:**
    username=<nume\>
    password=<parola\>

    **Output:**  
    - `SUCCESS: User adaugat cu succes`  
    - Mesaj de eroare

- **`get_users`**  
    Afișează toți utilizatorii.  
    **Output:**  
    - Lista utilizatorilor  
    - Mesaj de eroare

- **`delete_user`**  
    Șterge un utilizator.  
    **Input:**
    username=<nume\>

    **Output:**  
    - `SUCCESS: Utilizator șters`  
    - Mesaj de eroare

### Funcționalități Filme (utilizator)

- **`get_movies`**  
    Afișează toate filmele.  
    **Output:** Lista filmelor

- **`get_movie`**  
    Afișează detalii despre un film.  
    **Input:**
    id=<id_film>

    **Output:** Detalii film

- **`add_movie`**  
    Adaugă un film nou.  
    **Input:**
    title=<titlu\>
    year=<an\>
    description=<descriere\>
    rating=<rating\>

    **Output:**  
    - `SUCCESS: Film adăugat`  
    - Mesaj de eroare

- **`update_movie`**  
    Actualizează datele unui film.  
    **Input:**
    id=<id_film\>
    title=<titlu\>
    year=<an\>
    description=<descriere\>
    rating=<rating\>

    **Output:**  
    - `SUCCESS: Film actualizat`  
    - Mesaj de eroare

- **`delete_movie`**  
    Șterge un film.  
    **Input:**
    id=<id_film>

    **Output:**  
    - `SUCCESS: Film șters`  
    - Mesaj de eroare

### Funcționalități Colecții

- **`get_collections`**  
    Afișează toate colecțiile.  
    **Output:** Lista colecțiilor

    - **`get_collection`**  
    Afișează o colecție.  
    **Input:**
    id=<id_colectie>

    **Output:** Detalii colecție

- **`add_collection`**  
    Creează o colecție nouă și adaugă filme în ea.  
    **Input:**
    title=<titlu\>
    num_movies=<număr>
    movie_id[0]=<id>
    ...
    movie_id[n]=<id>

    **Output:**  
    - `SUCCESS: Colecție adăugată`  
    - Mesaj de eroare

- **`add_movie_to_collection`**  
    Adaugă un film într-o colecție.  
    **Input:**
    collection_id=<id_colectie>
    movie_id=<id_film>

    **Output:**  
    - `SUCCESS: Film adăugat în colecție`  
    - Mesaj de eroare

- **`delete_movie_from_collection`**  
    Elimină un film dintr-o colecție.  
    **Input:**
    collection_id=<id_colectie>
    movie_id=<id_film>

    **Output:**  
    - `SUCCESS: Film șters din colecție`  
    - Mesaj de eroare

- **`delete_collection`**  
    Șterge o colecție.  
    **Input:**
    id=<id_colectie>

    **Output:**  
    - `SUCCESS: Colecție ștearsă`  
    - Mesaj de eroare

### Alte Comenzi

- **`exit`**  
    Închide aplicația.

### Detalii
Pentru cookies/token care trebuie să persiste între cereri am folosit variabilele globale: admin_cookie, user_cookie, jwt_token 
și pentru a evita relogarea se verifică dacă lungimea acestora este diferită de 0.

### Surse:
- schelet laborator 9 - https://gitlab.cs.pub.ro/pcom/pcom-laboratoare-public/-/tree/master/lab9 
    Am adaugat functiile compute_delete_request și compute_put_request pentru cererile HTTP de tip DELETE și PUT si am extins toate functiile 
    cu un parametru - const char *jwt_token - pentru a putea trimite tokenul JWT necesar pentru accesul la librărie.
- biblioteca parson - https://github.com/kgabis/parson - extragerea datelor din răspunsurile JSON