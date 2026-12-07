#pragma once

#include "site_context.h"
#include "template_engine.h"

// Fills the per-page <head> variables used by templates/layout/base.html:
// canonical_url, og_type, og_title, og_description.
//
// url_path is the page's path under base_url ("" for the home page).
// title and description may be NULL or empty; they fall back to the
// site_title and site_description of config.json.
void set_page_meta(TemplateContext* context, const char* url_path, const char* og_type, const char* title, const char* description);

// Post page: the description is the front matter `description` if the post has one,
// otherwise the post's excerpt, otherwise the site default.
// The context must already hold the post's front matter and `title`.
void set_post_meta(TemplateContext* post_context, const NavNode* node);
