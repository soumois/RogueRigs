---
id: wbp-ui-trash-icon
description: "WBP_UI_TrashIcon: temporary trash can icon drawn from flat images, used by the save card and the delete modal until task-594."
parent: blueprints-ui-index
kind: doc
---
# WBP_UI_TrashIcon

- asset_path: /Game/RogueRigs/UI/Shared/WBP_UI_TrashIcon
- parent_class: UserWidget (no C++ base)
- purpose: trash can icon of [[wbp-save-card]] and [[wbp-delete-save]]; temporary look (task-593, provisional), replaced by the icon of [[task-594-meta-progression-look]].
- components: IconBox (SizeBox 48 x 52, the root) > IconCanvas: Handle, Lid, Body (white flat images), Slot1..Slot3 (dark flat images), point anchors at fixed offsets (an icon at its native size, the [[umg-layout]] exception). The user of the icon tints it through the widget ColorAndOpacity.
- exposed_defaults: none.
- events: none.
- logic_in_bp: none.
- assets: none.
- owner_agent: agent-bp

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-save-card]] — trash button icon.
- [[wbp-delete-save]] — modal icon.
