-- Pandoc filter: point repository Markdown links at their mirrored HTML pages.
function Link(link)
  local markdown_path, suffix = link.target:match("^(.-%.md)(.*)$")
  if markdown_path then
    link.target = markdown_path:sub(1, -4) .. ".html" .. suffix
  end
  return link
end
