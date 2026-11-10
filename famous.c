#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define URL "https://zenquotes.io/api/random"

struct buf {
    char  *data;
    size_t len;
};

static size_t collect(void *src, size_t size, size_t nmemb, void *userp) {
    size_t add = size * nmemb;
    struct buf *b = userp;
    char *p = realloc(b->data, b->len + add + 1);
    if (!p) return 0;
    b->data = p;
    memcpy(b->data + b->len, src, add);
    b->len += add;
    b->data[b->len] = '\0';
    return add;
}

/* Minimal extractor for a top-level JSON string field. Avoids pulling in a
   full JSON library; the upstream response is a one-element array holding a flat object.
   Handles the standard string escapes but not \uXXXX. */
static char *json_string(const char *json, const char *key) {
    size_t klen = strlen(key);
    const char *p = json;
    while ((p = strchr(p, '"'))) {
        const char *k = p + 1;
        if (strncmp(k, key, klen) != 0 || k[klen] != '"') { p = k; continue; }
        p = k + klen + 1;
        while (*p == ' ' || *p == '\t') p++;
        if (*p++ != ':') continue;
        while (*p == ' ' || *p == '\t') p++;
        if (*p++ != '"') return NULL;

        size_t cap = 64, n = 0;
        char  *out = malloc(cap);
        if (!out) return NULL;
        while (*p && *p != '"') {
            char c;
            if (*p == '\\' && p[1]) {
                switch (p[1]) {
                    case 'n': c = '\n'; break;
                    case 'r': c = '\r'; break;
                    case 't': c = '\t'; break;
                    case 'b': c = '\b'; break;
                    case 'f': c = '\f'; break;
                    default:  c = p[1]; break;
                }
                p += 2;
            } else {
                c = *p++;
            }
            if (n + 1 >= cap) {
                cap *= 2;
                char *np = realloc(out, cap);
                if (!np) { free(out); return NULL; }
                out = np;
            }
            out[n++] = c;
        }
        out[n] = '\0';
        return out;
    }
    return NULL;
}

int main(void) {
    struct buf body = {0};
    int rc = 1;

    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "curl init failed\n");
        return 1;
    }
    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, collect);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "famous/1.0");

    CURLcode cc = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (cc != CURLE_OK || !body.data) {
        fprintf(stderr, "Could not reach quote service.\n");
        goto done;
    }

    char *quote  = json_string(body.data, "q");
    char *author = json_string(body.data, "a");
    if (!quote || !author) {
        fprintf(stderr, "Could not parse quote service response.\n");
        free(quote); free(author);
        goto done;
    }

    printf("%s\n\n    -- %s\n", quote, author);
    free(quote); free(author);
    rc = 0;

done:
    free(body.data);
    return rc;
}
