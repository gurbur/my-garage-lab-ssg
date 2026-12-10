#pragma once

#include "list_head.h"
#include "hash_table.h"
#include "template_engine.h"

typedef struct NavNode {
	char* name;
	char* full_path;
	char* output_path;
	char* slug;
	char* excerpt;
	bool is_directory;

	struct list_head children;
	struct list_head sibling;
} NavNode;

typedef struct {
	NavNode* root;
	HashTable* fast_lookup_by_name;
	HashTable* fast_lookup_by_path;
} SiteContext;

// Scans the vault into a nav tree. The build output folder (output_dir, relative to the vault)
// and the build cache folder are never scanned, so stale copies of built files can not shadow
// the real vault files in link and embed lookups. output_dir may be NULL.
SiteContext* create_site_context(const char* vault_path, const char* output_dir);
void free_site_context(SiteContext* context);

void generate_sidebar_html(SiteContext* s_context, TemplateContext* global_context);
void generate_breadcrumb_html(NavNode* current_node, TemplateContext* local_context, SiteContext* s_context);

