FROM postgres:17
LABEL authors="cookj"
RUN apt-get update \
    && apt-get install -y g++ libpqxx-dev libcpp-httplib-dev make libcppunit-dev nlohmann-json3-dev
WORKDIR /app
COPY . .

ENV POSTGRES_DB=db
ENV POSTGRES_USER=user
ENV POSTGRES_PASSWORD=password

RUN (su postgres /usr/local/bin/docker-entrypoint.sh postgres &) \
    && sleep 5 \
    && make test all

#psql -U user -d db

ENTRYPOINT ["/bin/bash"]