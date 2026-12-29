# Hindustani24 — Brand Guidelines & Mobile Design System (v1.0)

> **Status:** Design Phase Deliverable (Section 11 & Section 15 of `general_propot.md`)  
> **Primary Market:** India (Android-first, budget-device optimized, Hindi & English bilingual)  
> **Visual References:** `D:\FLUTTER_PROJECTS\Hindustani24\.agents\GUI\image.png` & `hindustani24_svg_assets/`

---

## 1. Brand Analysis & Guidelines

### 1.1 Brand Identity Analysis (from `image.png`)
The original Hindustani24 visual identity is built around high-trust, high-legibility Indian broadcast and print cues:
- **Primary Mark:** White capsule/pill container (`#FFFFFF`) with a 2–3dp `#E9362B` red border. Inside sits the bold, slightly italicized Devanagari wordmark **हिंदुस्तानी** in Brand Blue (`#2454B8`), paired with **24** in Primary Red (`#E9362B`) and **.com** in Ink (`#171717`) tucked at the bottom-right.
- **Taglines:**
  - Hindi: **"भारत की हर खबर सबसे पहले!"** (`#2454B8`, underscored by a tapered red swoosh `#E9362B`).
  - English: **"Breaking News • Classifieds / Chat • Meet People"** (`#171717` / `#2454B8`, underscored by a tapered red swoosh).
- **Signature Motifs:**
  - Solid `#E9362B` category ribbon directly under the app bar with an inverted white pill (`#FFFFFF` fill, `#E9362B` text) for the active category.
  - Red `• LIVE` breaking badge (`#E9362B`) with high-contrast white text.
  - Decorative red wave (`brand-red-wave.svg`) reserved strictly for splash, onboarding, and promotional banners—never inside dense reading feeds.

### 1.2 Logo Usage Rules
1. **Authoritative Asset:** Always use the official Hindustani24 capsule logo artwork in the App Bar, Splash Screen, and Onboarding. Never reconstruct the main logo with plain unstyled system text in production.
2. **Minimum Sizes:**
   - Top App Bar Wordmark: `height: 32dp` (min `28dp`).
   - Splash Screen Hero Logo: `width: 220dp` (min `180dp`).
   - App Launcher Icon (`app-icon.svg` concept): `1024×1024` adaptive icon with `#E9362B` background and centered white pill monogram.
3. **Clear Space:** Maintain at least `8dp` clear space around the pill border on all sides.
4. **Dark Mode Treatment:** Keep the logo pill `#FFFFFF` with `#E9362B` border even on dark surfaces so brand recognition remains 100% consistent.

---

## 2. Color System & Design Tokens

### 2.1 Core Brand & Semantic Tokens

| Token | Light Mode | Dark Mode | Usage |
| :--- | :--- | :--- | :--- |
| `brand.red` | `#E9362B` | `#F0483E` | Primary CTA, active tab, LIVE badge, category ribbon |
| `brand.redDark` | `#C91912` | `#C91912` | Pressed states, gradient accent, wave stroke |
| `brand.blue` | `#2454B8` | `#4C7EE6` | Wordmark, links, verified/seller badges, secondary actions |
| `bg.canvas` | `#F6F7F9` | `#0F1115` | Screen background |
| `bg.surface` | `#FFFFFF` | `#181B22` | Cards, bottom bar, app bar, sheets |
| `bg.surfaceAlt` | `#EEF2F7` | `#222733` | Category tiles, input fields, skeleton base |
| `text.primary` | `#171717` | `#F3F4F6` | Headlines, body text, primary labels |
| `text.secondary` | `#737373` | `#9CA3AF` | Timestamps, publisher meta, subtitles |
| `text.inverse` | `#FFFFFF` | `#FFFFFF` | Text on `#E9362B` or dark image overlays |
| `border.subtle` | `#E5E7EB` | `#2A303C` | Card hairlines, dividers |
| `status.success` | `#15803D` | `#22C55E` | Verified seller, online status, saved toast |
| `status.warning` | `#B45309` | `#F59E0B` | Sponsored label, pending moderation |
| `status.error` | `#B91C1C` | `#EF4444` | Network error, validation, report/block |

### 2.2 Contrast & Accessibility
- All body and headline text meets **WCAG AA (>= 4.5:1)** on both `#FFFFFF` and `#181B22`.
- Image-overlay headlines (Hero card, Video feed) use a mandatory bottom scrim: `linear-gradient(180deg, rgba(0,0,0,0) 35%, rgba(0,0,0,0.84) 100%)`.

---

## 3. Typography (Hindi Devanagari + English Latin)

### 3.1 Font Families
- **Hindi / Devanagari:** `Noto Sans Devanagari` (bundled/cached via `google_fonts` or local `.ttf` assets to guarantee identical rendering on low-cost Android OEMs without missing matras/conjuncts).
- **English / Latin:** `Plus Jakarta Sans` or `Inter` for UI/headlines; `Noto Sans` fallback.
- **Article Body:** `Noto Sans Devanagari` (HI) / `Noto Serif` or `Inter` (EN) with user-adjustable scale.

### 3.2 Type Scale (Android `sp`)
*Note: Devanagari requires ~1.45×–1.55× line-height so upper matras (ि, ी, े, ै, ं) and lower matras (ु, ू, ृ) never clip.*

| Role | Size (EN / HI) | Weight | Line Height | Usage |
| :--- | :--- | :--- | :--- | :--- |
| `display.hero` | `22sp / 22sp` | 700 (Bold) | `1.35` | Article headline, Hero card |
| `title.screen` | `18sp / 19sp` | 700 (Bold) | `1.35` | App bar title, section headers |
| `title.card` | `15sp / 16sp` | 600 (SemiBold) | `1.42` | Feed card headline (max 2–3 lines) |
| `body.article` | `16sp / 17sp` (scalable 14–22) | 400 (Regular) | `1.65` | Long-form article reading |
| `body.default` | `14sp / 14.5sp` | 400 (Regular) | `1.50` | Descriptions, chat, comments |
| `label.tab` | `12sp / 12.5sp` | 600 (SemiBold) | `1.25` | Category chips, bottom nav |
| `meta.caption` | `11.5sp / 12sp` | 500 (Medium) | `1.30` | Time ago, source, view counts |

---

## 4. Spacing, Radius, Elevation & Motion

- **Spacing Grid:** `4dp` base unit (`4, 8, 12, 16, 20, 24, 32`). Standard screen horizontal padding: `16dp`. Card internal padding: `12dp`.
- **Border Radius (Restrained, Editorial):**
  - Cards & Tiles: `12dp` (avoid excessive pill-shaped cards).
  - Thumbnails: `8dp`.
  - Filter Chips / LIVE Badge: `999dp` (pill) or `6dp` (compact tag).
  - Buttons & Inputs: `10dp`.
- **Elevation / Shadows:** Prefer crisp `1dp` `#E5E7EB` hairlines over heavy drop shadows to keep rendering fast on budget Android GPUs.
- **Motion:** Max `180ms–220ms` ease-out transitions; disable parallax/blur-heavy effects on low-RAM devices.

---

## 5. Iconography & Asset Specifications

All UI icons use the 26+ `24×24` stroke SVG set in `.agents/GUI/hindustani24_svg_assets/icons/` (`stroke-width: 1.8–2.0`, `round` caps/joins):
- **Bottom Nav (5):** `home.svg`, `video.svg`, `jobs.svg`, `community.svg`, `profile.svg`
- **Top Bar & Actions:** `menu.svg`, `search.svg`, `bell.svg`, `bookmark.svg`, `share.svg`, `arrow-left.svg`, `chevron-right.svg`, `close.svg`, `plus.svg`, `filter.svg`
- **Content & Meta:** `news.svg`, `trending.svg`, `clock.svg`, `globe.svg`, `football.svg`, `location.svg`, `language.svg`, `sun.svg`
- **Social & Safety:** `heart.svg`, `comment.svg`, `market.svg`, `shield.svg`, `settings.svg`

---

## 6. Navigation Architecture

1. **Bottom Navigation Bar (5 Primary Destinations):**
   - **Home** (`होम`) — Breaking ticker, categories, featured & latest news.
   - **Videos** (`वीडियो`) — Short vertical news reels + video feed.
   - **Jobs & Classifieds** (`रोज़गार`) — Jobs, property, vehicles, electronics, services.
   - **Community** (`समुदाय`) — City/topic groups, polls, posts, and Chat access.
   - **Profile** (`प्रोफाइल`) — Saved news, followed topics/publishers, listings, settings.
2. **Top Application Bar (Contextual):**
   - **Home:** Menu drawer (`≡`) + Centered Hindustani24 Pill Logo + Search (`🔍`) + Notifications (`🔔`).
   - **Sub-screens:** Back arrow + Screen Title + Contextual Search/Filter/Share.

---

## 7. Complete 13-Screen MVP Inventory & State Matrix

| # | Screen | Core Purpose | Key Components | States Covered |
| :--- | :--- | :--- | :--- | :--- |
| 1 | **Splash** | Brand entry & fast startup | Official pill logo, Hindi tagline, red wave, subtle loader | Loading |
| 2 | **Onboarding** | Language, location & interests | HI/EN selector, State/City picker, topic chips, Skip/Guest CTA | Default, Selected |
| 3 | **Home News Feed** | Primary daily news discovery | Red category bar, `• LIVE` ticker, Hero card, news list, weather strip, native ad slot | Loaded, Loading (Skeleton), Empty, Error |
| 4 | **Breaking News** | Real-time developing stories | `• LIVE` header, chronological timeline cards, push alert toggle | Loaded, Loading, Empty, Error |
| 5 | **Category Screen** | Browse by beat & region | 3×3 icon grid (`भारत`, `दुनिया`, `खेल`, etc.), Popular News list | Loaded, Loading, Empty |
| 6 | **Article Details** | Distraction-free reading | Hero image, attribution, `A-/A+` font control, TTS bar, body, source link, sponsored tag, related | Loaded, Loading, Error |
| 7 | **Search** | Bilingual HI/EN global search | Search bar, scope tabs (News/Video/Jobs/Community), trending tags, results | Loaded, Empty (No match), Initial |
| 8 | **Video Feed** | Vertical news shorts & clips | Category chips, 9:16 vertical player / card list, captions, like/share/bookmark, related news | Loaded, Buffering, Error |
| 9 | **Jobs & Classifieds** | Local marketplace & jobs | 7 category chips, location filter, featured listings, post-ad CTA, seller contact | Loaded, Empty, Error |
| 10 | **Community** | City & topic social groups | Group switcher, posts, polls, reactions, comments, report/block sheet | Loaded, Empty, Error |
| 11 | **Chat** | Private 1:1 messaging | Conversations list, message thread, image share, block/report/spam guard | Loaded, Empty |
| 12 | **Profile** | Personal hub | Avatar, followed topics/publishers, saved news, my listings, my communities | Loaded (User/Guest) |
| 13 | **Settings** | Preferences & data control | Language (HI/EN + roadmap), Theme (Light/Dark), Notifications, Offline cache, Privacy | Default |

---

## 8. Responsive Mobile Breakpoints

- **Compact / Budget Android (`360dp × 780dp`):** Minimum `44×44dp` touch targets, single-column feed, compact `84×72dp` card thumbnails, 2-line headline truncation.
- **Standard Phone (`393dp × 852dp`):** Default design canvas.
- **Large Phone / Phablet (`412dp+`):** Increased horizontal margins (`20dp`) or 2-column classifieds grid.
