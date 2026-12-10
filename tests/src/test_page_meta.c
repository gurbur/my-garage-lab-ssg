#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/include/site_context.h"
#include "../../src/include/template_engine.h"
#include "../../src/include/build_process.h"
#include "../../src/include/page_meta.h"

static TemplateContext* create_site_config_context(void) {
	TemplateContext* context = create_template_context();
	add_to_context(context, "base_url", "https://example.com");
	add_to_context(context, "site_title", "테스트 블로그");
	add_to_context(context, "site_description", "테스트 블로그의 기본 설명");
	return context;
}

// Renders the base layout and prints only its icon / canonical / description / Open Graph lines.
static void print_meta_lines(const char* label, TemplateContext* context) {
	char* page_html = render_template("templates/layout/base.html", context);
	if (!page_html) {
		fprintf(stderr, "Unable to render templates/layout/base.html\n");
		exit(EXIT_FAILURE);
	}

	printf("[%s]\n", label);
	for (char* line = strtok(page_html, "\n"); line; line = strtok(NULL, "\n")) {
		if (strstr(line, "rel=\"canonical\"") || strstr(line, "rel=\"icon\"") || strstr(line, "name=\"description\"") || strstr(line, "property=\"og:")) {
			printf("%s\n", line);
		}
	}
	free(page_html);
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <input_markdown_file>\n", argv[0]);
		return EXIT_FAILURE;
	}
	const char* input_filename = argv[1];

	SiteContext* s_context = create_site_context(".", "ssg_output");
	NavNode* node = ht_get(s_context->fast_lookup_by_path, input_filename);
	FILE* md_file = fopen(input_filename, "r");
	if (!node || !md_file) {
		fprintf(stderr, "Unable to open markdown file (path must be relative to the project root): %s\n", input_filename);
		if (md_file) fclose(md_file);
		free_site_context(s_context);
		return EXIT_FAILURE;
	}

	// Home page: nothing but the site config.
	TemplateContext* home_context = create_site_config_context();
	set_page_meta(home_context, "", "website", NULL, NULL);
	print_meta_lines("home", home_context);

	// Post page: front matter first, then the file name as the title when it has none.
	TemplateContext* post_context = create_site_config_context();
	free(parse_front_matter(md_file, post_context));
	fclose(md_file);

	if (get_from_context(post_context, "title") == NULL) {
		char* title_no_ext = strdup(node->name);
		char* dot = strrchr(title_no_ext, '.');
		if (dot) *dot = '\0';
		add_to_context(post_context, "title", title_no_ext);
		free(title_no_ext);
	}

	set_post_meta(post_context, node);
	print_meta_lines("post", post_context);

	free_template_context(home_context);
	free_template_context(post_context);
	free_site_context(s_context);

	return EXIT_SUCCESS;
}
