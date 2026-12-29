# tiny-webserver

A tiny web server written from scratch in C, built to learn how the web works.

## What it can do

- Serve a home page (`/`) and an about page (`/about`) from HTML files
- Show "Page not found!" with a `404` for unknown pages or a missing HTML file
- Handle several browsers at once, using one child process per connection

## How to run it

On Linux or WSL, from the project folder:

```
gcc main.c -o webserver
./webserver
```

Then open http://127.0.0.1:8000 in your browser. Press Ctrl+C to stop the server.

## Limits

This is a learning project, not a server for real use. It only answers on your own computer, and pages must be smaller than 4 KB.