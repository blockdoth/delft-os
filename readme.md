Building a new version of the gdb-arm-none-eabi image
```shell
docker build -f gdb.Dockerfile -t processeus/gdb-arm-none-eabi:14.1.4 .
```
Then push the new image to the Docker Hub
```shell
docker push processeus/gdb-arm-none-eabi:14.1.4
```

