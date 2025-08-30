**Web2Paper** is a simple HTML-to-PDF service in C++ using cpp-httplib and wkhtmltopdf.

### Build (Linux)
```bash
mkdir -p build && \
cd build && \
cmake .. && \
make && \
cp ./web2paper ../
cd ..
```

### Run
```bash
./web2paper 0.0.0.0 8080
```

### Test
```bash
curl -X POST "http://localhost:8080/convert" \
    -H "Content-Type: text/html; charset=UTF-8" \
    --data-binary @inputs/input.html -o out.pdf
```