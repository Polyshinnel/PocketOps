#pragma once

#include <cstdint>

#include "ui/Renderer.h"
#include "ui/components/ListItem.h"
#include "input/KeyEvent.h"

namespace pocketops::ui {

    enum class ListEvent : uint8_t {
        None,
        SelectionChanged,
        Activated
    };

    class List {
    public:
        static constexpr int32_t NoSelection = -1;

        explicit List(
            const Rect& bounds,
            int32_t itemHeight = 22
        );

        void setBounds(const Rect& bounds);
        const Rect& bounds() const;

        void setItems(
            const ListItem* items,
            int32_t count
        );

        int32_t count() const;

        void setItemHeight(int32_t height);

        int32_t visibleCount() const;
        int32_t scrollOffset() const;

        int32_t selectedIndex() const;
        const ListItem* selectedItem() const;

        bool setSelectedIndex(int32_t index);

        bool moveUp();
        bool moveDown();

        void setWrapNavigation(bool enabled);
        void setScrollbarVisible(bool visible);

        void setFocused(bool focused);
        bool isFocused() const;

        ListEvent handleEvent(
            const input::KeyEvent& event
        );

        void render(Renderer& renderer) const;

    private:
        Rect _bounds;

        const ListItem* _items = nullptr;

        int32_t _count = 0;
        int32_t _itemHeight;

        int32_t _selectedIndex = NoSelection;
        int32_t _scrollOffset = 0;
        int32_t _pressedIndex = NoSelection;

        bool _wrapNavigation = true;
        bool _scrollbarVisible = true;
        bool _focused = true;

        bool moveSelection(int32_t direction);

        void ensureSelectionVisible();

        void renderScrollbar(
            Renderer& renderer
        ) const;
    };

}