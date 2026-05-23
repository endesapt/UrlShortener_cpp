-- Миграция 002: партиционирование таблицы links по created_at (range, monthly)
-- ВНИМАНИЕ: старая таблица links УДАЛЯЕТСЯ вместе с данными!

-- Удаляем старую таблицу (если есть)
DROP TABLE IF EXISTS links CASCADE;

-- Создаём партиционированную таблицу
-- id = Snowflake ID (BIGINT), не SERIAL — генерируется в приложении
CREATE TABLE links (
    id         BIGINT NOT NULL,
    slug       TEXT NOT NULL,
    long_url   TEXT NOT NULL,
    owner_id   TEXT NOT NULL DEFAULT 'anonymous',
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    expires_at TIMESTAMPTZ,
    is_active  BOOLEAN NOT NULL DEFAULT true,
    PRIMARY KEY (id, created_at)  -- partition key должен быть в PK
) PARTITION BY RANGE (created_at);

-- Партиции на 6 месяцев (с мая 2026 по октябрь 2026)
CREATE TABLE links_2026_05 PARTITION OF links
    FOR VALUES FROM ('2026-05-01') TO ('2026-06-01');

CREATE TABLE links_2026_06 PARTITION OF links
    FOR VALUES FROM ('2026-06-01') TO ('2026-07-01');

CREATE TABLE links_2026_07 PARTITION OF links
    FOR VALUES FROM ('2026-07-01') TO ('2026-08-01');

CREATE TABLE links_2026_08 PARTITION OF links
    FOR VALUES FROM ('2026-08-01') TO ('2026-09-01');

CREATE TABLE links_2026_09 PARTITION OF links
    FOR VALUES FROM ('2026-09-01') TO ('2026-10-01');

CREATE TABLE links_2026_10 PARTITION OF links
    FOR VALUES FROM ('2026-10-01') TO ('2026-11-01');

-- Индексы (без UNIQUE на slug — уникальность гарантирует Snowflake ID)
CREATE INDEX idx_links_slug ON links(slug);
CREATE INDEX idx_links_owner ON links(owner_id, created_at DESC);
