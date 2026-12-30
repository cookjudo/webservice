## Description

This is a web service that allows a user to sign up, sign in, sign out. Users can upload files, download files, list files, delete files, 
all in their given folder which is stored on a server. The service starts at the home page where there are two href links labeled Sign In and Sign out. Sign in will 
lead to a new page where user can put their username and password, given they have already sign up before. The sign up page is similar but instead creates an account 
for the user given that username hasn't been already taken. When an account is created, a user id is created which is linked to the username. The server creates a new 
folder for the user, named after their user id, in which the user's files will be stored. After a user sign's up or sign's in they land on a page where they can manage 
their files. 

## Architecture

```
 +-----------+        +-----------------------+
 |  Browser  |        | Web Client / Test App |
 +-----------+        +-----------------------+
       ^                          ^
       | HTTP                     | HTTP
       v                          v
+--------------------------------------------------+
|                      Docker                      |
|  +--------------------------------------------+  |
|  |                HTTP server                 |  |
|  +--------------------------------------------+  |
|         |                        |               |
|         v                        v               |
|  +-------------+   +--------------------------+  |
|  | Postgres DB |   |    User file storage     |  |
|  +-------------+   +--------------------------+  |
+--------------------------------------------------+
```

Todo: Convert Http to Https

## DB Schema

**users**

| Column | Description |
| --- | --- |
| `user_id` | Unique ID, also the user's folder name |
| `username` | Unique username |
| `password` | User's password |

Todo: convert clear text password to one way hash

**sessions**

| Column | Description |
| --- | --- |
| `session_id` | Unique session ID |
| `user_id` | User the session belongs to |
| `creation_timestamp` | When the session was created |

## Filesystem Schema

```
./userimages/
├── <user_id_1>/
│   ├── <file_1>
│   └── <file_2>
└── <user_id_2>/
    ├── <file_1>
    └── <file_2>
```


## How To Build:

docker build . -t myimage

## How To Test:

make test

## How To Run:

docker run -it myimage -p 3000:3000 &emsp; #start a container using the image and expose port 3000

docker run -it -p 3000:3000 -v C:\Users\cookj\projects\webservice:/app myimage

<inside_container> su postgres /usr/local/bin/docker-entrypoint.sh postgres & &emsp; #start postgres database

<inside_container> ./bin/server &emsp; #run http server
