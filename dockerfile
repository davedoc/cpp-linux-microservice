FROM ubuntu:24.04
WORKDIR /app
COPY ./build/service /app/service

EXPOSE 8080
CMD ["./service"]
