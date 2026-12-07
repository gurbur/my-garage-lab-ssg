#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "../include/page_meta.h"
#include "../include/dynamic_buffer.h"

static void append_escaped_attribute(DynamicBuffer* buffer, const char* text) {
	for (const char* p = text; *p; p++) {
		switch (*p) {
			case '&': buffer_append_formatted(buffer, "&amp;"); break;
			case '<': buffer_append_formatted(buffer, "&lt;"); break;
			case '>': buffer_append_formatted(buffer, "&gt;"); break;
			case '"': buffer_append_formatted(buffer, "&quot;"); break;
			default:  buffer_append_formatted(buffer, "%c", *p); break;
		}
	}
}

static void add_attribute_to_context(TemplateContext* context, const char* key, const char* text) {
	DynamicBuffer* buffer = create_dynamic_buffer(256);
	append_escaped_attribute(buffer, text);
	char* escaped = destroy_buffer_and_get_content(buffer);
	add_to_context(context, key, escaped);
	free(escaped);
}

static const char* value_or_default(const char* value, TemplateContext* context, const char* default_key) {
	if (value && *value) return value;
	const char* default_value = get_from_context(context, default_key);
	return default_value ? default_value : "";
}

void set_page_meta(TemplateContext* context, const char* url_path, const char* og_type, const char* title, const char* description) {
	const char* base_url = get_from_context(context, "base_url");
	if (!base_url) base_url = "";

	// Same form as the <loc> entries of sitemap.xml: base_url/ for the home page, base_url/slug otherwise.
	DynamicBuffer* url_buffer = create_dynamic_buffer(256);
	buffer_append_formatted(url_buffer, "%s/%s", base_url, url_path ? url_path : "");
	char* url = destroy_buffer_and_get_content(url_buffer);

	add_attribute_to_context(context, "canonical_url", url);
	add_attribute_to_context(context, "og_type", og_type);
	add_attribute_to_context(context, "og_title", value_or_default(title, context, "site_title"));
	add_attribute_to_context(context, "og_description", value_or_default(description, context, "site_description"));

	free(url);
}

// Front matter values are kept as raw text. Obsidian wraps a value in quotes when it
// contains characters such as ':', so strip one pair of matching quotes and undo their escapes.
// Returns NULL when there is no usable text.
static char* dup_front_matter_text(const char* value) {
	if (!value || !*value) return NULL;

	size_t len = strlen(value);
	char quote = value[0];
	if (len < 2 || (quote != '"' && quote != '\'') || value[len - 1] != quote) {
		return strdup(value);
	}

	char* text = malloc(len - 1);
	size_t j = 0;
	for (size_t i = 1; i < len - 1; i++) {
		bool has_next = (i + 1 < len - 1);
		if (quote == '"' && value[i] == '\\' && has_next && (value[i + 1] == '"' || value[i + 1] == '\\')) {
			i++;
		} else if (quote == '\'' && value[i] == '\'' && has_next && value[i + 1] == '\'') {
			i++;
		}
		text[j++] = value[i];
	}
	text[j] = '\0';

	if (j == 0) {
		free(text);
		return NULL;
	}
	return text;
}

void set_post_meta(TemplateContext* post_context, const NavNode* node) {
	char* description = dup_front_matter_text(get_from_context(post_context, "description"));
	const char* summary = description ? description : node->excerpt;

	set_page_meta(post_context, node->slug, "article", get_from_context(post_context, "title"), summary);

	free(description);
}
