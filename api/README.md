# Hindustani24 PHP + MySQL API

## Upload & Setup (3 Steps)
1. **Import SQL Schema:** Import `db_tables.sql` into your MySQL/MariaDB database. All tables use the **`h24_`** prefix (`h24_categories`, `h24_sources`, `h24_news`, `h24_videos`, `h24_classifieds`, `h24_community_posts`, `h24_users`, `h24_reports`, `h24_chat_messages`, etc.).
2. **Configure DB Credentials:** Copy `db.config.prod.php.example` to `db.config.prod.php` (or `db.config.local.php.example` to `db.config.local.php` for localhost) and fill in `DB_HOST`, `DB_NAME`, `DB_USER`, `DB_PASS`, and `JWT_SECRET`.
3. **Verify & Add News Sources:**
   - Open `https://your-domain.com/api/health.php` to verify DB connection & `h24_` table counts.
   - Add your news source base URIs via `POST /api/sources/create.php` or directly into `h24_sources` (`base_uri`, `feed_url`, `category`, `language`).
