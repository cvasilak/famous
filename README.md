# famous 

A tiny C program that prints a random quote fetched from [ZenQuotes](https://zenquotes.io/).

## Requirements

- A C compiler
- libcurl development headers (e.g. `libcurl4-openssl-dev`)

## Usage

```bash
make
./famous
```

For something more fun, pipe it through `cowsay` and `lolcat` for a rainbow-colored talking cow:

```bash
./famous | cowsay | lolcat
```

### Example output

```
 ________________________________________
/ Our Greatest Fear Should Not Be Of     \
| Failure But Of Succeeding At Things In |
| Life That Don't Really Matter.         |
|                                        |
\ -- Francis Chan                        /
 ----------------------------------------
        \   ^__^
         \  (oo)\_______
            (__)\       )\/\
                ||----w |
                ||     ||
```

(With `lolcat` in the pipeline, the above is rendered in rainbow colors in your terminal.)
