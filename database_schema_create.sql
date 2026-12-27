CREATE TABLE IF NOT EXISTS users (
    user_id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS sessions (
    user_id UUID,
    session_id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    creation_timestamp TIMESTAMP DEFAULT NOW()
);