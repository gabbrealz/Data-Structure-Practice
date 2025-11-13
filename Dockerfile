FROM frolvlad/alpine-gxx:latest AS build
WORKDIR /build
COPY data_structs data_structs/
COPY main.cpp .
RUN g++ -static -o main main.cpp

FROM scratch
WORKDIR /executable
COPY --from=build /build/main .
ENTRYPOINT [ "./main" ]