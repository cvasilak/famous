# famous 

A tiny Bash script that prints a random quote fetched from [dummyjson.com](https://dummyjson.com/quotes/random).

## Requirements

- `curl`
- `jq`

## Usage

```bash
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
